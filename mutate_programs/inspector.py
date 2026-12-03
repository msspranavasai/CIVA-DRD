"""Conservative lexical screening, not a semantic applicability oracle."""
import re

_TOKEN = re.compile(r'//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'')

def inspect_source(source):
    # Join preprocessor continuations before removing comments and strings.
    code = re.sub(r'\\\r?\n', ' ', source)
    code = _TOKEN.sub(lambda m: re.sub(r'[^\n]', ' ', m.group()), code)
    pragmas = re.findall(r'^\s*#\s*pragma\s+omp\s+([^\n]+)', code, re.M)
    omp = '\n'.join(pragmas)
    def word(s):
        return bool(re.search(r'\b(?:' + s + r')\b', omp))
    def call(s):
        return bool(re.search(r'\b(?:' + s + r')\s*\(', code))
    def token(s):
        return bool(re.search(s, code))
    lock = call(r'omp_(?:set|test|set_nest|test_nest)_lock') and call(r'omp_unset_(?:nest_)?lock')
    mutex = call(r'pthread_mutex_(?:lock|trylock|timedlock)') and call(r'pthread_mutex_unlock')
    task = word(r'task|taskloop')
    return {
        'omp_atomic': word('atomic'), 'omp_critical': word('critical'),
        'omp_lock': lock, 'omp_private': word('private|firstprivate'),
        'omp_reduction': word('reduction|in_reduction|task_reduction'),
        'omp_lastprivate': word('lastprivate'),
        'omp_barrier': word('barrier|for|sections|single|workshare|loop|parallel'),
        'omp_task_sync': word('taskwait|taskgroup') or word('taskloop'),
        'omp_depend': word('depend'), 'omp_workshare': word('for|sections|loop|taskloop|distribute'),
        'omp_task': task, 'omp_parallel': word('parallel'),
        'omp_nested_hint': sum(bool(re.search(r'\b(?:parallel|task|taskloop)\b', p)) for p in pragmas) >= 2,
        'pthread_mutex': mutex, 'pthread_join': call('pthread_join'),
        'pthread_barrier': call('pthread_barrier_wait'),
        'pthread_create': call('pthread_create'),
        'pthread_cond': call(r'pthread_cond_\w+'),
        'atomic': token(r'\b(?:_Atomic|atomic_\w+|__atomic_\w+|__sync_\w+)\b|\bstd\s*::\s*atomic\b'),
        'index_or_pointer': token(r'\[|->|\b(?:malloc|calloc|realloc)\s*\(') or token(r'\*\s*\w+'),
        'conditional': token(r'\b(?:if|switch)\s*\('),
        'loop': token(r'\b(?:for|while)\s*\('),
        'gpu_hint': word('target'),
    }

# Direct syntax prerequisites only. Broad rules remain REVIEW candidates.
DIRECT = {
    'OMP_L1_R1':'omp_atomic', 'OMP_L1_R2':'omp_critical', 'OMP_L1_R3':'omp_lock',
    'OMP_L2_R1':'omp_private', 'OMP_L2_R2':'omp_reduction', 'OMP_L2_R3':'omp_lastprivate',
    'OMP_L3_R1':'omp_barrier', 'OMP_L3_R2':'omp_task_sync', 'OMP_L3_R3':'omp_depend',
    'OMP_L3_R4':'omp_workshare',
    'PTH_L1_R1':'pthread_mutex', 'PTH_L1_R2':'pthread_mutex', 'PTH_L1_R3':'atomic',
    'PTH_L3_R1':'pthread_join', 'PTH_L3_R2':'pthread_barrier', 'PTH_L3_R3':'pthread_mutex',
}

def screen_rule(rule_id, features):
    prerequisite = DIRECT.get(rule_id)
    if prerequisite:
        if features[prerequisite]:
            return 'DIRECT_MATCH', prerequisite
        return 'NO_DIRECT_MATCH', prerequisite
    return 'SEMANTIC_REVIEW', 'Requires analysis of sharing, aliasing, ordering or control flow'
