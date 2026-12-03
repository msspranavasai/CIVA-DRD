#!/usr/bin/env python3
"""Analyze CIVA CSV results and optionally compare a program-level baseline CSV.

Interactive: python3 analyze_civa_results.py
CLI: python3 analyze_civa_results.py results.csv -o analysis.txt
CLI: python3 analyze_civa_results.py results.csv --baseline baseline.csv -o analysis.txt
Standard library only. Never modifies inputs or overwrites a report.
"""
from __future__ import annotations

import argparse
import csv
import math
import re
import statistics as st
import sys
from collections import Counter, defaultdict
from pathlib import Path


def norm(value):
    return re.sub(r'[^a-z0-9]+', '_', str(value or '').strip().lower()).strip('_')


def path(value):
    return Path(str(value).strip().strip('"\'')).expanduser().resolve()


def read_csv(p):
    with p.open(encoding='utf-8-sig', newline='') as f:
        reader = csv.DictReader(f)
        names = [norm(h) for h in (reader.fieldnames or [])]
        if not names or not all(names) or len(set(names)) != len(names):
            raise ValueError(f'{p.name}: missing or ambiguous CSV headers')
        rows = []
        for row in reader:
            if None in row:
                raise ValueError(f'{p.name}: extra values on line {reader.line_num}')
            if any(str(v or '').strip() for v in row.values()):
                rows.append({norm(k): (v or '').strip() for k, v in row.items()})
    return names, rows


def col(names, *aliases, required=True):
    for alias in aliases:
        if norm(alias) in names:
            return norm(alias)
    if required:
        raise ValueError(f'Missing column: expected one of {aliases}. Found: {", ".join(names)}')
    return None


def label(v):
    s = norm(v)
    if s in {'race','racy','data_race','race_detected','yes','true','1'}:
        return 'RACE'
    if s in {'no_race','norace','race_free','no_data_race','non_racy','safe','no','false','0'}:
        return 'NO_RACE'
    return None


def classification(v):
    s = norm(v)
    if s in {'tp','true_positive'}: return 'TP'
    if s in {'tn','true_negative'}: return 'TN'
    if s in {'fp','false_positive'}: return 'FP'
    if s in {'fn','false_negative'}: return 'FN'
    if s in {'unsupported','not_supported','not_applicable','n_a','na'}: return 'UNSUPPORTED'
    if s in {'inconclusive','inc','no_verdict','no_result','unknown','validation_error','compile_error','runtime_error','timeout','error','failed','failure','compilation_error','execution_error','no_phases'}: return 'INCONCLUSIVE'
    return None


def number(v, integer=False):
    if v is None or not str(v).strip(): return None
    try: x = float(v)
    except (TypeError, ValueError): return None
    if not math.isfinite(x) or x < 0 or (integer and not x.is_integer()): return None
    return int(x) if integer else x


def divide(a, b): return a / b if b else None


def percentile(xs, q):
    if not xs: return None
    xs = sorted(xs)
    i = (len(xs)-1)*q
    lo, hi = math.floor(i), math.ceil(i)
    return xs[lo] + (xs[hi]-xs[lo])*(i-lo)


def dataset(pid, row, suite):
    if pid.upper().startswith('DRB'): return 'DataRaceBench'
    if re.fullmatch(r'P\d+', pid, re.I): return 'Collected dataset'
    return row.get(suite, '') or 'Unknown dataset'


def load_civa(p):
    names, rows = read_csv(p)
    idc = col(names,'ID','program_id','File','filename')
    model = col(names,'Model','programming_model')
    expected = col(names,'Expected_Label','ground_truth','Key')
    first = col(names,'Predicted_First_Attempt','first_attempt_prediction',required=False)
    final = col(names,'Predicted_Final','final_prediction',required=False)
    cls = col(names,'Classification',required=False)
    if not final and not cls: raise ValueError('Need Predicted_Final or Classification')
    attempts = col(names,'Total_Attempts','Attempts',required=False)
    duration = col(names,'Duration_Sec','Duration (s)','duration_seconds','duration',required=False)
    repairs = col(names,'Repairs_Used',required=False)
    suite = col(names,'Benchmark_Suite','Dataset',required=False)
    flags = {name:col(names,name,required=False) for name in ('Compile_Succeeded','Validation_Passed','Runtime_Succeeded')}
    warnings = Counter()
    records = []
    for i,r in enumerate(rows,2):
        pid = r[idc].strip()
        if not pid: raise ValueError(f'CIVA row {i}: blank program ID')
        truth = label(r[expected])
        if not truth: raise ValueError(f'CIVA row {i} ({pid}): unknown ground truth {r[expected]!r}')
        actual = classification(r.get(cls))
        pred = label(r.get(final))
        if pred:
            derived = {('RACE','RACE'):'TP',('NO_RACE','NO_RACE'):'TN',('NO_RACE','RACE'):'FP',('RACE','NO_RACE'):'FN'}[truth,pred]
            if actual and actual != derived: raise ValueError(f'CIVA row {i} ({pid}): Classification {actual} conflicts with ground truth/final prediction ({derived})')
            actual = derived
        elif not actual:
            actual = classification(r.get(final))
        if actual not in {'TP','TN','FP','FN','INCONCLUSIVE','UNSUPPORTED'}:
            warnings[f'Unrecognized final outcome {r.get(cls) or r.get(final)!r}; counted as inconclusive'] += 1
            actual = 'INCONCLUSIVE'
        if actual in {'TP','FN'} and truth != 'RACE' or actual in {'TN','FP'} and truth != 'NO_RACE':
            raise ValueError(f'CIVA row {i} ({pid}): classification conflicts with ground truth')
        # Blank first-attempt data is unavailable, not automatically incorrect.
        first_raw = r.get(first,'')
        first_correct = label(first_raw)==truth if first_raw else None
        rec = dict(id=pid, key=pid.casefold(), model=norm(r[model]) or 'unknown', dataset=dataset(pid,r,suite), truth=truth,
                   cls=actual, first=first_correct, attempts=number(r.get(attempts),True), duration=number(r.get(duration)), repairs=number(r.get(repairs),True))
        for name,c in flags.items(): rec[name]=label(r.get(c))
        records.append(rec)
    if not records: raise ValueError('CIVA CSV contains no program rows')
    return records,warnings


def metrics(rows):
    n=len(rows); c=Counter(r['cls'] for r in rows)
    tp,tn,fp,fn=(c[k] for k in ('TP','TN','FP','FN'))
    decided=tp+tn+fp+fn; correct=tp+tn
    races=sum(r['truth']=='RACE' for r in rows); safe=n-races
    p=divide(tp,tp+fp); recall=divide(tp,tp+fn)
    f1=divide(2*tp,2*tp+fp+fn)
    allrecall=divide(tp,races)
    return dict(n=n,races=races,safe=safe,tp=tp,tn=tn,fp=fp,fn=fn,inc=c['INCONCLUSIVE'],unsupported=c['UNSUPPORTED'],decided=decided,correct=correct,
                accuracy=divide(correct,n),coverage=divide(decided,n),decided_accuracy=divide(correct,decided),precision=p,recall=recall,f1=f1,
                all_recall=allrecall,all_f1=divide(2*tp,2*tp+fp+(races-tp)),specificity=divide(tn,tn+fp),all_specificity=divide(tn,safe),
                fpr=divide(fp,fp+tn),fnr=divide(fn,fn+tp),race_unresolved=races-tp-fn,safe_unresolved=safe-tn-fp)


class Report:
    def __init__(self): self.lines=[]
    def title(self,s): self.lines.extend(['',s,'='*len(s)])
    def field(self,name,v,kind='num'):
        if v is None: s='N/A'
        elif kind=='pct': s=f'{v*100:.2f}%'
        elif kind=='pp': s=f'{v*100:+.2f} pp'
        elif kind=='ratio': s=f'{v:.2f}x'
        elif isinstance(v,float): s=f'{v:.4f}' if kind=='precise' else f'{v:.2f}'
        else: s=str(v)
        self.lines.append(f'{name:<49} : {s}')
    def text(self,s): self.lines.append(s)
    def render(self): return '\n'.join(self.lines).lstrip()+'\n'


def report_metrics(out, m):
    for field,key in [('Total programs','n'),('Ground truth: race','races'),('Ground truth: no race','safe'),('True positives (TP)','tp'),('True negatives (TN)','tn'),('False positives (FP)','fp'),('False negatives (FN)','fn'),('Inconclusive / no verdict','inc'),('Unsupported','unsupported'),('Conclusive programs','decided'),('Correct predictions (TP + TN)','correct'),('Unresolved race programs','race_unresolved'),('Unresolved no-race programs','safe_unresolved')]: out.field(field,m[key])
    for field,key in [('Overall accuracy','accuracy'),('Detection coverage','coverage'),('Conclusive accuracy','decided_accuracy'),('Precision','precision'),('Recall (conclusive)','recall'),('F1 (conclusive)','f1'),('Recall (all race programs)','all_recall'),('F1 (unresolved races treated as missed)','all_f1'),('Specificity (conclusive)','specificity'),('Specificity (all no-race programs)','all_specificity'),('False positive rate (conclusive)','fpr'),('False negative rate (conclusive)','fnr')]: out.field(field,m[key],'pct')


def report_refinement(out,rows):
    known=[r for r in rows if r['first'] is not None]
    fc=sum(r['first'] for r in known)
    end=sum(r['cls'] in {'TP','TN'} for r in known)
    recovered=sum(not r['first'] and r['cls'] in {'TP','TN'} for r in known)
    regressed=sum(r['first'] and r['cls'] not in {'TP','TN'} for r in known)
    out.field('Programs with recorded first attempt',len(known))
    out.field('Missing first-attempt data',len(rows)-len(known))
    out.field('First-attempt correct predictions',fc if known else None)
    out.field('Final correct (same first-attempt cohort)',end if known else None)
    out.field('First-attempt accuracy',divide(fc,len(known)),'pct')
    out.field('Final accuracy (same cohort)',divide(end,len(known)),'pct')
    out.field('Recovered programs',recovered if known else None)
    out.field('Regressed programs',regressed if known else None)
    out.field('Net additional correct predictions',recovered-regressed if known else None)
    out.field('Absolute accuracy improvement',divide(end-fc,len(known)),'pp')
    out.field('Relative accuracy improvement',divide(end-fc,fc),'pct')
    return known,fc,end,recovered,regressed


def numeric_stats(out,rows,key,unit):
    vals=[r[key] for r in rows if r.get(key) is not None]
    out.field(f'{unit}: recorded values',len(vals))
    out.field(f'{unit}: missing/invalid values',len(rows)-len(vals))
    out.field(f'Mean {unit}',st.mean(vals) if vals else None)
    out.field(f'Median {unit}',st.median(vals) if vals else None)
    out.field(f'Minimum {unit}',min(vals) if vals else None)
    out.field(f'Maximum {unit}',max(vals) if vals else None)
    out.field(f'Standard deviation of {unit} (sample)',st.stdev(vals) if len(vals)>1 else None)
    for q in (.90,.95): out.field(f'{int(q*100)}th percentile {unit}',percentile(vals,q))
    return vals


def efficiency(out,rows):
    a=numeric_stats(out,rows,'attempts','attempts')
    if a:
        for i,n in sorted(Counter(a).items()): out.field(f'Programs with {i} attempt(s)',n)
        out.field('Single-attempt rate (recorded attempts)',divide(a.count(1),len(a)),'pct')
        out.field('Programs with more than one attempt',sum(v>1 for v in a))
        out.field('Total recorded attempts',sum(a))
    d=numeric_stats(out,rows,'duration','duration (s)')
    out.field('Cumulative recorded duration (s)',sum(d) if d else None)
    out.field('Cumulative recorded duration (h)',sum(d)/3600 if d else None)
    r=[v['repairs'] for v in rows if v['repairs'] is not None]
    out.field('Programs with recorded repair counts',len(r))
    out.field('Mean recorded instrumentation repairs',st.mean(r) if r else None)
    out.field('Total recorded instrumentation repairs',sum(r) if r else None)
    for flag in ('Compile_Succeeded','Validation_Passed','Runtime_Succeeded'):
        vals=[v[flag] for v in rows if v[flag] is not None]
        if vals:
            passed=vals.count('RACE') # label(TRUE) maps to RACE; here means true
            out.field(f'{flag}: success count',passed)
            out.field(f'{flag}: success rate (recorded)',divide(passed,len(vals)),'pct')


def load_baselines(p,civa):
    names, rows=read_csv(p)
    idc=col(names,'ID','program_id','File','filename')
    key=col(names,'Key','Expected_Label','ground_truth')
    by_id={r['key']:r for r in civa}
    if len(by_id)!=len(civa): raise ValueError('CIVA contains repeated IDs; resolve to one result per program before baseline matching')
    seen=set(); matched=[]; extra=[]
    for r in rows:
        pid=r[idc].casefold()
        if not pid or pid in seen: raise ValueError(f'Blank or duplicate baseline ID: {r[idc]!r}')
        seen.add(pid)
        if pid not in by_id: extra.append(r[idc]); continue
        src=by_id[pid]
        if label(r[key])!=src['truth']: raise ValueError(f'Ground-truth mismatch for {src["id"]}')
        matched.append((src,r))
    tools={}; notes=[]
    for tool in ('Archer','TSan','ROMP'):
        cls=col(names,f'{tool} vs key',f'{tool}_classification',f'{tool}_vs_ground_truth',required=False)
        result=col(names,f'{tool} result',f'{tool}_prediction',required=False)
        if not cls and not result: continue
        t=col(names,f'{tool} time (s)',f'{tool}_duration_sec',f'{tool}_time_sec',required=False)
        a=col(names,f'{tool} attempts',required=False)
        rr=[]
        for src,r in matched:
            v=classification(r.get(cls)); pred=label(r.get(result))
            if not v and pred:
                v={('RACE','RACE'):'TP',('NO_RACE','NO_RACE'):'TN',('NO_RACE','RACE'):'FP',('RACE','NO_RACE'):'FN'}[src['truth'],pred]
            if not v: v=classification(r.get(result))
            if not v:
                notes.append(f'{tool} {src["id"]}: unknown outcome {r.get(cls) or r.get(result)!r}; counted as inconclusive')
                v='INCONCLUSIVE'
            if v in {'TP','FN'} and src['truth']!='RACE' or v in {'TN','FP'} and src['truth']!='NO_RACE': raise ValueError(f'{tool} {src["id"]}: classification conflicts with ground truth')
            rr.append(dict(id=src['id'],key=src['key'],truth=src['truth'],model=src['model'],dataset=src['dataset'],cls=v,duration=number(r.get(t)),attempts=number(r.get(a),True)))
        tools[tool]=rr
    if not tools: raise ValueError('No recognized Archer, TSan or ROMP columns in baseline CSV')
    return tools,[src for src,_ in matched],extra,sorted(set(by_id)-seen),notes


def baseline_compare(out,tool,civa,base):
    cm,bm=metrics(civa),metrics(base)
    out.field('CIVA matched overall accuracy',cm['accuracy'],'pct')
    out.field(f'{tool} matched overall accuracy',bm['accuracy'],'pct')
    if cm['accuracy'] is not None and bm['accuracy'] is not None: out.field('Accuracy difference (CIVA minus baseline)',cm['accuracy']-bm['accuracy'],'pp')
    out.field('FP reduction relative to baseline',divide(bm['fp']-cm['fp'],bm['fp']),'pct')
    out.field('FN reduction relative to baseline',divide(bm['fn']-cm['fn'],bm['fn']),'pct')
    if cm['f1'] is not None and bm['f1'] is not None: out.field('Conclusive F1 difference',cm['f1']-bm['f1'],'pp')
    pairs=[(c,b) for c,b in zip(civa,base) if c.get('duration') is not None and b.get('duration') is not None and b['cls']!='UNSUPPORTED' and c['cls']!='UNSUPPORTED']
    out.field('Paired programs with recorded runtimes',len(pairs))
    if pairs:
        cv=st.mean(c['duration'] for c,b in pairs); bv=st.mean(b['duration'] for c,b in pairs)
        out.field('CIVA paired mean duration (s)',cv); out.field(f'{tool} paired mean duration (s)',bv)
        out.field('Runtime ratio (CIVA / baseline)',divide(cv,bv),'ratio')
    out.field('CIVA correct, baseline not correct',sum(c['cls'] in {'TP','TN'} and b['cls'] not in {'TP','TN'} for c,b in zip(civa,base)))
    out.field('Baseline correct, CIVA not correct',sum(b['cls'] in {'TP','TN'} and c['cls'] not in {'TP','TN'} for c,b in zip(civa,base)))


def build_report(civa_path,baseline_path=None):
    rows,warnings=load_civa(civa_path); out=Report(); m=metrics(rows)
    out.title('CIVA DATA RACE DETECTION | RESULTS ANALYSIS')
    out.field('CIVA input',civa_path); out.field('Baseline input',baseline_path or 'Not supplied')
    out.field('Unique program IDs',len({r['key'] for r in rows}))
    repeats=Counter(r['key'] for r in rows)
    duplicate_ids=[k for k,v in repeats.items() if v>1]
    out.field('Repeated program IDs',len(duplicate_ids))
    if duplicate_ids: out.text('WARNING: repeated IDs are counted as separate runs; overall counts are not unique-program counts. IDs: '+', '.join(duplicate_ids))
    for note,n in warnings.items(): out.text(f'WARNING ({n} rows): {note}')
    out.title('01. ABSTRACT METRICS')
    for field,key in [('Evaluated program rows','n'),('Correct predictions','correct')]: out.field(field,m[key])
    for field,key in [('Overall accuracy','accuracy'),('Detection coverage','coverage')]: out.field(field,m[key],'pct')
    for model in ('openmp','pthreads'):
        subset=[r for r in rows if r['model']==model]
        out.field(f'{model} programs',len(subset)); out.field(f'{model} overall accuracy',metrics(subset)['accuracy'],'pct')
    report_refinement(out,rows)
    a=[r['attempts'] for r in rows if r['attempts'] is not None]; d=[r['duration'] for r in rows if r['duration'] is not None]
    out.field('Average attempts per program',st.mean(a) if a else None)
    out.field('Median duration per program (s)',st.median(d) if d else None)
    out.title('02. OVERALL DETECTION PERFORMANCE'); report_metrics(out,m)
    for section,group in [('03. DATASET ANALYSIS','dataset'),('04. PROGRAMMING MODEL ANALYSIS','model')]:
        out.title(section)
        groups=defaultdict(list)
        for r in rows: groups[r[group]].append(r)
        for name,rs in sorted(groups.items()):
            out.title(f'{name} | {len(rs)} rows'); report_metrics(out,metrics(rs)); report_refinement(out,rs); efficiency(out,rs)
    out.title('05. ITERATIVE INSTRUMENTATION REFINEMENT'); report_refinement(out,rows)
    out.title('06. ATTEMPTS AND EXECUTION DURATION'); efficiency(out,rows)
    if baseline_path:
        out.title('07. BASELINE COMPARISON')
        if duplicate_ids:
            out.text('Baseline comparison skipped: repeated CIVA IDs must be resolved before one-to-one matching.')
        else:
            tools,matched,extra,missing,notes=load_baselines(baseline_path,rows)
            out.field('Matched program IDs',len(matched)); out.field('Baseline-only IDs (excluded)',', '.join(extra) or 'None'); out.field('CIVA-only IDs (excluded)',', '.join(missing) or 'None')
            for note in notes: out.text('WARNING: '+note)
            for tool,base in tools.items():
                out.title(f'{tool} | all matched programs'); report_metrics(out,metrics(base)); numeric_stats(out,base,'duration','duration (s)'); numeric_stats(out,base,'attempts','attempts'); baseline_compare(out,tool,matched,base)
                supported=[(c,b) for c,b in zip(matched,base) if c['cls']!='UNSUPPORTED' and b['cls']!='UNSUPPORTED']
                out.title(f'{tool} | common supported subset'); out.field('Common supported programs',len(supported))
                baseline_compare(out,tool,[c for c,b in supported],[b for c,b in supported])
                both=[(c,b) for c,b in supported if c['cls'] in {'TP','TN','FP','FN'} and b['cls'] in {'TP','TN','FP','FN'}]
                out.title(f'{tool} | common conclusive subset'); out.field('Common conclusive programs',len(both)); baseline_compare(out,tool,[c for c,b in both],[b for c,b in both])
                for model in sorted({r['model'] for r in matched}):
                    pairs=[(c,b) for c,b in zip(matched,base) if c['model']==model]
                    out.title(f'{tool} | {model} matched comparison'); out.field('Matched programs',len(pairs)); baseline_compare(out,tool,[c for c,b in pairs],[b for c,b in pairs])
    out.title('METRIC DEFINITIONS AND NOTES')
    out.text('Overall accuracy = (TP + TN) / all included rows. Unresolved and unsupported outcomes count as unsuccessful.\nCoverage = (TP + TN + FP + FN) / all included rows.\nConclusive accuracy = (TP + TN) / conclusive rows.\nPrecision = TP / (TP + FP); conclusive recall = TP / (TP + FN).\nAll-race recall = TP / all ground-truth race programs.\nFirst-attempt improvement compares only rows with a recorded first attempt. Blank first-attempt values are excluded and reported.\nNumeric summaries exclude missing, nonnumeric, negative or nonfinite values. Percentiles use linear interpolation.\nCumulative duration sums per-program durations; it is not elapsed wall-clock time when using parallel workers.\nBaseline comparisons match exact program IDs (case-insensitive) and verify ground truth. They do not establish identical hardware, tool settings or timeout policies.\nSupported and conclusive subsets answer different questions; do not compare unmatched denominators.\nN/A indicates a missing value or undefined denominator. Model groups use recorded Model labels; dataset groups use DRB/P-number ID prefixes, then Benchmark_Suite if available.')
    return out.render()


def main(argv=None):
    parser=argparse.ArgumentParser(description=__doc__,formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('csv',nargs='?',help='Combined CIVA results CSV')
    parser.add_argument('--baseline',help='Optional program-level baseline CSV')
    parser.add_argument('-o','--output',help='Output text report (default: input name + _analysis.txt)')
    args=parser.parse_args(argv)
    try:
        interactive=args.csv is None
        src=path(args.csv or input('CIVA results CSV path: '))
        base=args.baseline
        if interactive and base is None: base=input('Baseline CSV path (press Enter to skip): ').strip()
        base=path(base) if base else None
        dest=path(args.output) if args.output else src.with_name(src.stem+'_analysis.txt')
        if dest in {src,base}: raise ValueError('Output must differ from input files')
        if dest.suffix.lower()!='.txt': raise ValueError('Output filename must end in .txt')
        if dest.exists(): raise FileExistsError(f'Output already exists: {dest}. Use -o with a new name.')
        report=build_report(src,base)
        dest.parent.mkdir(parents=True,exist_ok=True)
        with dest.open('x',encoding='utf-8') as f: f.write(report)
        print(f'Analysis saved to:\n{dest}')
    except (OSError,ValueError,csv.Error,EOFError) as exc:
        print(f'Error: {exc}',file=sys.stderr); return 1
    except KeyboardInterrupt:
        print('\nCancelled.',file=sys.stderr); return 130
    return 0


if __name__=='__main__': raise SystemExit(main())
