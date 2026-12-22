// Dựng đề PreVOI MinhfxbCP ngày 2 thành HTML để in ra PDF.
// Chạy: KATEX_DIR=<thư mục node_modules/katex> node tools/make_pdf.mjs <file .html ra> <số trang>
// rồi in bằng Chrome:  chrome --headless --no-pdf-header-footer --print-to-pdf=<file .pdf> <file .html>
import { readFileSync, writeFileSync, readdirSync } from 'node:fs';
import { createRequire } from 'node:module';
import path from 'node:path';
const KATEX_DIR = process.env.KATEX_DIR;
const katex = createRequire(path.join(KATEX_DIR, 'package.json'))(KATEX_DIR);
const ROOT = path.resolve(path.dirname(new URL(import.meta.url).pathname), '..');
const BAI = ['Bai4_themayman', 'Bai5_phatsong', 'Bai6_kenhtuoi'];
const PAGES = String(process.argv[3] ?? '5').padStart(2, '0');
const esc = (s) => s.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
const tex = (t, d) => katex.renderToString(t, { displayMode: d, throwOnError: true, output: 'html' });
const inline = (s) => { let o = '', p = 0;
  for (const m of s.matchAll(/`([^`]+)`|\*\*([^*]+)\*\*|\$([^$\n]+)\$/g)) {
    o += esc(s.slice(p, m.index)); o += m[1] !== undefined ? `<code>${esc(m[1])}</code>` : m[2] !== undefined ? `<b>${inline(m[2])}</b>` : tex(m[3], false); p = m.index + m[0].length; }
  return o + esc(s.slice(p)); };
const md = (s) => s.trim().split(/\n\s*\n/).map((b) => b.startsWith('$$') ? tex(b.replace(/^\$\$|\$\$$/g, ''), true)
  : b.startsWith('- ') ? `<ul>${b.split(/\n(?=- )/).map((x) => `<li>${inline(x.slice(2))}</li>`).join('')}</ul>` : `<p>${inline(b)}</p>`).join('');
const num = (x, n = 1) => x.toFixed(n).replace('.', ',');
const test = (b, n, e) => { for (const d of readdirSync(path.join(ROOT, b, 'tests'))) { try { return readFileSync(path.join(ROOT, b, 'tests', d, `${String(n).padStart(2, '0')}.${e}`), 'utf8').trimEnd(); } catch { /* thư mục khác */ } } throw new Error(b + n); };
const M = BAI.map((b) => JSON.parse(readFileSync(path.join(ROOT, 'de', b, 'meta.json'), 'utf8')));
let h = `<table class="head"><tr><td><b>PREVOI MINHFXBCP</b><hr class="s"><div class="box"><b>ĐỀ THI THỬ</b></div><br><i>(Đề thi có ${PAGES} trang)</i></td>
<td><b>KỲ THI THỬ CHỌN HỌC SINH GIỎI QUỐC GIA<br>TRUNG HỌC PHỔ THÔNG NĂM 2027</b><hr>Môn thi: <b>TIN HỌC</b><br>Thời gian: <b>180 phút</b> <i>(không kể thời gian giao đề)</i><br><b>Ngày thi thứ hai</b> <i>(PreVOI MinhfxbCP ngày 2)</i></td></tr></table>
<h1>TỔNG QUAN ĐỀ THI</h1><table class="g ov"><tr><th>Bài</th><th>Tên bài</th><th>File chương trình</th><th>File dữ liệu</th><th>File kết quả</th><th>Thời gian</th><th>Bộ nhớ</th></tr>
${M.map((m) => { const c = m.code.toLowerCase(); return `<tr><td><b>Bài ${m.bai}</b></td><td class="l">${m.title}</td><td><code>${c}.*</code></td><td><code>${c}.inp</code></td><td><code>${c}.out</code></td><td>${num(m.time_limit_ms / 1000)} giây</td><td>${m.memory_limit_mb} MB</td></tr>`; }).join('')}</table>
<p class="n">Dấu <code>*</code> được thay thế bởi <code>pas</code>, <code>cpp</code> hoặc <code>py</code> của ngôn ngữ lập trình được sử dụng tương ứng là <b>Pascal</b>, <b>C++</b> hoặc <b>Python</b>.</p>
<p class="n"><b><i>Hãy lập trình giải các bài toán sau:</i></b></p>`;
BAI.forEach((b, k) => { const m = M[k], c = m.code.toLowerCase(), rd = (f) => readFileSync(path.join(ROOT, 'de', b, f), 'utf8'), S = JSON.parse(rd('samples.json'));
  h += `<div class="t"><b>Bài ${m.bai}. ${m.title.toUpperCase()}</b><i>(${num(m.total)} điểm)</i></div>${md(rd('body.md'))}
<p class="n k"><b>Dữ liệu:</b> Vào từ file văn bản <code><b>${c}.inp</b></code>:</p><div class="io">${md(rd('input.md'))}</div>
<p class="n"><b>Kết quả:</b> Ghi ra file văn bản <code><b>${c}.out</b></code> ${inline(rd('output.md').trim().replace(/^M/, 'm'))}</p>
<div class="kk"><p class="n k"><b>Ví dụ:</b></p><table class="g ex"><tr><th><code>${c}.inp</code></th><th><code>${c}.out</code></th></tr>${S.map((s) => `<tr><td><pre>${esc(test(b, s.test, 'inp'))}</pre></td><td><pre>${esc(test(b, s.test, 'out'))}</pre></td></tr>`).join('')}</table></div>
<div class="kk"><p class="n k"><b>Giải thích:</b></p><ul>${S.map((s, i) => `<li><i>Ví dụ ${i + 1}:</i> ${inline(s.explanation)}</li>`).join('')}</ul></div>
<div class="kk"><p class="n k"><b>Ràng buộc:</b></p><ul>${m.subtasks.map((s, i) => `<li><b>Subtask ${i + 1} (${s.percent}% số điểm):</b> ${inline(s.text)}</li>`).join('')}</ul></div>`; });
h += `<div class="kk"><p class="end"><b>-------------------- HẾT --------------------</b></p><p class="n"><i>- Thí sinh không được sử dụng tài liệu.</i></p><p class="n"><i>- Cán bộ coi thi không giải thích gì thêm.</i></p></div>`;
const css = `@page{size:A4;margin:21mm 20mm 20mm;@top-left{content:"Kỳ thi thử chọn HSG Quốc gia THPT năm 2027 – Môn: Tin học";font:italic 10.5pt "Times New Roman";border-bottom:.8pt solid #333;margin-bottom:3mm;vertical-align:bottom;padding-bottom:1mm;width:70%}@top-right{content:"Ngày thi thứ hai";font:italic 10.5pt "Times New Roman";border-bottom:.8pt solid #333;margin-bottom:3mm;vertical-align:bottom;padding-bottom:1mm;width:30%}@bottom-right{content:"Trang " counter(page) "/" counter(pages);font:italic 10.5pt "Times New Roman"}}
@page:first{margin-top:15mm;@top-left{content:none;border:0}@top-right{content:none;border:0}}
body{font:12pt/1.38 "Times New Roman",serif;margin:0;color:#000}h1{font-size:13.5pt;text-align:center;margin:12pt 0 8pt}p{margin:4pt 0;text-indent:24pt;text-align:justify}p.n,li p{text-indent:0}.io>p{text-indent:0}
.k{break-after:avoid}.kk{break-inside:avoid}ul{margin:3pt 0;padding-left:30pt}li{margin:2pt 0;text-align:justify}code,pre{font-family:Menlo,Consolas,monospace;font-size:9.6pt}pre{margin:0;line-height:1.4}
table.head{width:100%;text-align:center;border-collapse:collapse}.head td{vertical-align:top;width:58%}.head td:first-child{width:42%}hr{border:0;border-top:1pt solid #000;width:45%;margin:5pt auto 8pt}.box{display:inline-block;border:1pt solid #000;padding:3pt 14pt;margin-bottom:4pt}
.g{border-collapse:collapse;width:100%;margin:5pt 0 8pt}.g th,.g td{border:1pt solid #000;padding:4pt 7pt;vertical-align:top;text-align:left}.g th{background:#f2f2f2}.g tr{break-inside:avoid}.ov th,.ov td{text-align:center;vertical-align:middle}.ov td{white-space:nowrap}.ov td.l{text-align:left}.ex td,.ex th{width:50%}
.t{display:flex;justify-content:space-between;align-items:baseline;border-bottom:1pt solid #000;margin:15pt 0 7pt;padding-bottom:2pt;break-after:avoid}.t b{font-size:13.5pt}.end{text-align:center;text-indent:0;margin:14pt 0 8pt}.katex{font-size:1.03em}.katex-display{margin:7pt 0}`;
writeFileSync(process.argv[2], `<!DOCTYPE html><html lang="vi"><head><meta charset="utf-8"><title>PreVOI MinhfxbCP ngày 2</title><link rel="stylesheet" href="file://${KATEX_DIR}/dist/katex.min.css"><style>${css}</style></head><body>${h}</body></html>`);
