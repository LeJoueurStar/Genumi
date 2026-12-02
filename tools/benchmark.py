#!/usr/bin/env python3
"""Benchmark fonctionnel de Genumi (host).

Comparaison externe facultative : passe des couples label=chemin en arguments,
ex. `python3 tools/benchmark.py ref=/chemin/app.nwa`. Aucun nom d'app externe
n'est stocké dans le dépôt.
"""
import re, subprocess, sys, unicodedata
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SCRATCH = Path('C:/Users/UTILISATEUR/AppData/Local/hermes/cache/scratch')
PROMPTS = ROOT / 'bench' / 'prompts.tsv'
OUT_MD = ROOT / 'bench' / 'results.md'
APPS = {}
for _arg in sys.argv[1:]:
    if '=' in _arg:
        _label, _p = _arg.split('=', 1)
        _pp = Path(_p)
        if _pp.exists():
            APPS[_label] = _pp

def fold(s):
    s = unicodedata.normalize('NFKD', s)
    s = ''.join(c for c in s if not unicodedata.combining(c))
    return re.sub(r'[^a-z0-9]+', ' ', s.lower()).strip()

HARNESS = r'''
#include <stdio.h>
#include <string.h>
#include "engine.h"
int main(int argc, char **argv) {
  char line[1024], out[768];
  FILE *f = fopen(argv[1], "r");
  if (!f) return 2;
  while (fgets(line, sizeof line, f)) {
    line[strcspn(line, "\r\n")] = 0;
    char *tab = strchr(line, '\t'); if (tab) *tab = 0;
    answer_for(line, out, sizeof out, false);
    for (char *p = out; *p; p++) if (*p == '\n' || *p == '\r') *p = ' ';
    printf("%s\n", out);
  }
  return 0;
}
'''

def genumi_answers():
    c = SCRATCH / 'bench_genumi.c'
    exe = SCRATCH / 'bench_genumi'
    c.write_text(HARNESS, encoding='utf-8')
    cmd = ['gcc', '-std=gnu99', '-O0', '-DHOST=1', '-Isrc', str(c),
           'src/engine.c', 'src/kb.c', 'src/dict.c', 'src/tutor.c', 'src/courses.c', 'src/advanced.c',
           '-o', str(exe)]
    subprocess.run(cmd, cwd=ROOT, check=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    r = subprocess.run([str(exe), str(PROMPTS)], cwd=ROOT, check=True, stdout=subprocess.PIPE, text=True)
    outs = r.stdout.splitlines()
    while len(outs) < sum(1 for _ in PROMPTS.open(encoding='utf-8')):
        outs.append('')
    return outs

def app_lines(path):
    data = path.read_bytes()
    txt = data.decode('utf-8', errors='ignore')
    pat = re.compile(r'[\x20-\x7eÀ-ÿœŒæÆ\'’\-\?\|\(\)\[\],;:.\d]{12,}')
    return [fold(m.group(0)) for m in pat.finditer(txt)]

def main():
    rows = []
    for line in PROMPTS.read_text(encoding='utf-8').splitlines():
        if not line.strip() or line.startswith('#'): continue
        prompt, needle, cat = line.split('\t')
        rows.append((cat, prompt, needle))
    outs = genumi_answers()
    apps = {name: app_lines(p) for name, p in APPS.items() if p.exists()}
    lines = ['# Benchmark Genumi v0.2.0 (host)', '',
             'Genumi est exécuté réellement en host via answer_for.', '',
             '| catégorie | prompt | needle | Genumi | ' + ' | '.join(apps) + ' |', '|---|---|---|---|' + '---|' * len(apps)]
    score = {'Genumi': 0}
    score.update({n: 0 for n in apps})
    gaps = []
    for i, (cat, prompt, needle) in enumerate(rows):
        nf = fold(needle)
        g = nf in fold(outs[i]) if i < len(outs) else False
        marks = []
        for name, ls in apps.items():
            ok = any(nf in l for l in ls)
            marks.append('OK' if ok else 'X')
            score[name] += ok
        score['Genumi'] += g
        lines.append(f"| {cat} | {prompt} | {needle} | {'OK' if g else 'X'} | " + ' | '.join(marks) + ' |')
        if not g and any(m == 'OK' for m in marks):
            gaps.append((cat, prompt, needle, [n for n, m in zip(apps, marks) if m == 'OK']))
    lines += ['', '## Scores', '']
    for n, s in score.items():
        lines.append(f'- {n} : {s}/{len(rows)}')
    lines += ['', '## Gaps Genumi (présents ailleurs, absents de Genumi)', '']
    for cat, prompt, needle, where in gaps:
        lines.append(f'- [{cat}] `{prompt}` → needle `{needle}` trouvé dans : {", ".join(where)}')
    OUT_MD.write_text('\n'.join(lines) + '\n', encoding='utf-8')
    print('\n'.join(lines[- (len(score) + len(gaps) + 8):]))
    print('rapport:', OUT_MD)

if __name__ == '__main__':
    main()
