"""Offline planner: python -m mutate_programs.plan --scope all"""
import argparse
import csv
import hashlib
import json
from collections import Counter
from pathlib import Path
from .config import SOURCE_DIRS, REQUIREMENTS_DIR, METADATA_DIR, MODEL
from .inspector import inspect_source, screen_rule


def seeds(dataset):
    root = SOURCE_DIRS[dataset].resolve()
    with (root / 'key.csv').open(newline='', encoding='utf-8-sig') as f:
        reader = csv.DictReader(f)
        drb = dataset == 'dataracebench'
        required = {'File','Label'} if drb else {'file','label','Model'}
        if not required.issubset(reader.fieldnames or []):
            raise ValueError(f'{dataset}: unexpected headers {reader.fieldnames}')
        for row in reader:
            name = (row['File' if drb else 'file'] or '').strip()
            label = ' '.join((row['Label' if drb else 'label'] or '').lower().replace('_',' ').replace('-',' ').split())
            model = 'OpenMP' if drb else {'openmp':'OpenMP','pthread':'Pthreads','pthreads':'Pthreads'}.get((row['Model'] or '').strip().lower())
            path = (root / name).resolve()
            if not name or not path.is_relative_to(root) or not path.is_file() or path.suffix.lower() not in {'.c','.cpp','.cc','.cxx'} or label not in {'race','no race'} or model is None:
                yield None, f'{dataset}/{name}: missing or unsupported seed (label={label}, model={model})'
                continue
            yield {'dataset':dataset,'parent_file':name,'path':path,'parent_label':label,'concurrency_model':model,'gpu_offload':(row.get('GPU offload (target/teams)') or '').strip().lower()}, None


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--scope', choices=['all','race-free','racy'], default='all')
    p.add_argument('--dataset', choices=['all',*SOURCE_DIRS], default='all')
    p.add_argument('--output', type=Path, default=METADATA_DIR / 'planning')
    args = p.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    catalogs = {}
    for model, filename in [('OpenMP','openmp.json'),('Pthreads','pthreads.json')]:
        data = json.loads((REQUIREMENTS_DIR / filename).read_text())
        rules = [(int(level.split('_')[-1]), rule) for level, group in data.items() for rule in group]
        if len({r['id'] for _,r in rules}) != len(rules):
            raise ValueError(f'Duplicate rule IDs in {filename}')
        catalogs[model] = rules
    counts = Counter(); by_rule = Counter(); by_group = Counter(); seed_counts = Counter(); skipped = []; seen = set(); records = []; inspection = []
    for dataset in SOURCE_DIRS if args.dataset == 'all' else [args.dataset]:
        for seed, error in seeds(dataset):
            if error:
                skipped.append(error); continue
            key = (dataset,seed['parent_file'])
            if key in seen:
                skipped.append(f'Duplicate CSV entry: {key}'); continue
            seen.add(key)
            label = seed['parent_label']; model = seed['concurrency_model']
            seed_counts[(dataset,model,label)] += 1
            if (args.scope == 'race-free' and label != 'no race') or (args.scope == 'racy' and label != 'race'):
                continue
            raw = seed['path'].read_bytes(); digest = hashlib.sha256(raw).hexdigest()
            features = inspect_source(raw.decode('utf-8',errors='replace'))
            gpu = seed['gpu_offload'] in {'yes','true','1'} or features['gpu_hint']
            base = {k:v for k,v in seed.items() if k != 'path'}
            inspection.append({**base,'source_sha256':digest,'features':features})
            for level,rule in catalogs[model]:
                status, reason = screen_rule(rule['id'],features)
                mode = 'race-injection' if label == 'no race' else 'race-preserving'
                identity = json.dumps([dataset,seed['parent_file'],digest,rule['id'],mode,MODEL],separators=(',',':'))
                rec = {**base,'source_sha256':digest,'level':level,'rule_id':rule['id'],'race_kind':rule['kind'],'mode':mode,'generation_model':MODEL,'screening':status,'reason':reason,'offload_review':gpu,'mutation_id':hashlib.sha256(identity.encode()).hexdigest()[:20]}
                records.append(rec); counts[status]+=1; by_rule[(model,rule['id'],status)]+=1; by_group[(dataset,model,label,status)]+=1
    fields = ['mutation_id','dataset','parent_file','parent_label','concurrency_model','gpu_offload','source_sha256','level','rule_id','race_kind','mode','generation_model','screening','reason','offload_review']
    def write_csv(name, rows, header):
        with (args.output/name).open('w',newline='',encoding='utf-8') as f:
            w=csv.DictWriter(f,fieldnames=header); w.writeheader(); w.writerows(rows)
    write_csv('all_pairs.csv',records,fields)
    write_csv('candidate_pairs.csv',[r for r in records if r['screening']!='NO_DIRECT_MATCH'],fields)
    write_csv('direct_host_pairs.csv',[r for r in records if r['screening']=='DIRECT_MATCH' and not r['offload_review']],fields)
    write_csv('by_rule.csv',[{'model':m,'rule_id':r,'screening':s,'count':n} for (m,r,s),n in sorted(by_rule.items())],['model','rule_id','screening','count'])
    write_csv('by_dataset.csv',[{'dataset':d,'model':m,'label':l,'screening':s,'count':n} for (d,m,l,s),n in sorted(by_group.items())],['dataset','model','label','screening','count'])
    (args.output/'inspection.json').write_text(json.dumps(inspection,indent=2))
    (args.output/'skipped.txt').write_text('\n'.join(skipped))
    summary={'scope':args.scope,'catalog_sizes':{k:len(v) for k,v in catalogs.items()},'seeds':[{'dataset':d,'model':m,'label':l,'count':n} for (d,m,l),n in sorted(seed_counts.items())],'selected_seeds':len(inspection),'theoretical_pairs':len(records),'screening':dict(counts),'candidate_pairs':counts['DIRECT_MATCH']+counts['SEMANTIC_REVIEW'],'direct_host_pairs':sum(r['screening']=='DIRECT_MATCH' and not r['offload_review'] for r in records),'skipped_entries':len(skipped)}
    (args.output/'summary.json').write_text(json.dumps(summary,indent=2))
    print(json.dumps(summary,indent=2)); print(f'\nReports: {args.output}')
    print('No API calls made. Screening is not proof of applicability or race ground truth.')

if __name__ == '__main__':
    main()
