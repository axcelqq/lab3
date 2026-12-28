"""Convert gcov line counts to a standalone HTML coverage report."""
import html
import re
from pathlib import Path

files = sorted(Path(".").glob("*.gcov"))
results = []
for file in files:
    lines = file.read_text(errors="replace").splitlines()
    if not lines or "Source:../" not in lines[0]:
        continue
    name = lines[0].split("Source:../", 1)[1]
    if name == "tests.cpp" or "/" in name:
        continue
    covered = total = 0
    code = []
    for line in lines[1:]:
        match = re.match(r"\s*([^:]+):\s*(\d+):(.*)$", line)
        if not match:
            continue
        count, number, source = match.groups()
        if int(number) == 0:
            continue
        count = count.strip()
        color = "neutral"
        if count != "-":
            total += 1
            color = "miss"
            if count.rstrip("*").isdigit() and int(count.rstrip("*")) > 0:
                color = "hit"
                covered += 1
        code.append(f'<span class="{color}">{number:>4} {html.escape(count):>8} | {html.escape(source)}</span>')
    if total:
        results.append((name, covered, total, "\n".join(code)))
hit = sum(row[1] for row in results)
total = sum(row[2] for row in results)
if not total:
    raise SystemExit("No gcov production-source data")
percent = hit / total * 100
table = "".join(f'<tr><td><a href="#{n}">{n}</a></td><td>{h}/{t}</td><td>{h/t:.2%}</td></tr>' for n,h,t,_ in results)
sections = "".join(f'<h2 id="{n}">{n} — {h/t:.2%}</h2><pre>{code}</pre>' for n,h,t,code in results)
report = f'''<!doctype html><html lang="ru"><meta charset="utf-8"><title>Покрытие C++</title>
<style>body{{font:16px system-ui;max-width:1100px;margin:40px auto;padding:0 20px;color:#18324a}}table{{border-collapse:collapse;width:100%}}td,th{{border-bottom:1px solid #ddd;padding:8px;text-align:left}}pre{{overflow:auto;background:#f5f7fa;padding:12px;font-size:13px}}pre span{{display:block}}.hit{{background:#dcf7de}}.miss{{background:#ffd9d9}}.neutral{{color:#556575}}a{{color:#1454a0}}h1{{margin-bottom:0}}</style>
<h1>Покрытие кода C++</h1><h2>{percent:.2f}% — {hit} из {total} строк</h2>
<p>Источник: реальные счётчики GCC/gcov. Учтены все исполняемые строки собственного кода C++ (включая main, storage, registry и исполняемые строки заголовков). Тесты и системные заголовки исключены. Зелёный — выполнено, красный — не выполнено. Это покрытие строк, не ветвей.</p>
<table><tr><th>Файл</th><th>Строки</th><th>Покрытие</th></tr>{table}</table>{sections}</html>'''
Path("../../reports/cpp-coverage.html").write_text(report, encoding="utf-8")
print(f"C++ line coverage: {percent:.2f}% ({hit}/{total})")
if percent < 85:
    raise SystemExit("Coverage below 85%")
