// Dung chung cho tools/make_pdf.mjs cua cac ngay thi KSCL: doi Markdown cua de thanh HTML, cong thuc ve bang KaTeX.
export function markdown(katex) {
  const esc = (s) => s.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;').replace(/"/g, '&quot;');
  const tex = (t, display) => katex.renderToString(t, { displayMode: display, throwOnError: true, strict: 'error', output: 'html' });

  function inline(text) {
    let out = '', last = 0;
    for (const m of text.matchAll(/`([^`]+)`|\*\*([^*]+)\*\*|\$([^$\n]+)\$/g)) {
      out += esc(text.slice(last, m.index));
      if (m[1] !== undefined) out += `<code>${esc(m[1])}</code>`;
      else if (m[2] !== undefined) out += `<b>${inline(m[2])}</b>`;
      else out += tex(m[3], false);
      last = m.index + m[0].length;
    }
    return out + esc(text.slice(last));
  }
  function cells(line) {
    const t = line.trim().replace(/^\|/, '').replace(/\|$/, '');
    const out = []; let cur = '', q = null;
    for (const ch of t) {
      if (ch === '$' || ch === '`') q = q === ch ? null : q ?? ch;
      if (ch === '|' && !q) { out.push(cur.trim()); cur = ''; } else cur += ch;
    }
    return [...out, cur.trim()];
  }
  // Cung tap Markdown voi trang web (src/components/play/Markdown.tsx).
  function md(src) {
    const L = src.replace(/\r\n?/g, '\n').split('\n'); let i = 0, h = '';
    const isList = (l) => /^\s*([-*]|\d+[.)])\s+/.test(l);
    const isSep = (l) => /^\s*\|?\s*:?-+:?\s*(\|\s*:?-+:?\s*)*\|?\s*$/.test(l ?? '');
    while (i < L.length) {
      const l = L[i];
      if (!l.trim()) { i++; continue; }
      if (l.trim().startsWith('$$')) {
        let body = l.trim().slice(2);
        if (body.trimEnd().endsWith('$$')) { h += tex(body.trimEnd().slice(0, -2), true); i++; continue; }
        const parts = body.trim() ? [body] : []; i++;
        while (i < L.length && !L[i].trimEnd().endsWith('$$')) parts.push(L[i++]);
        if (i < L.length) { parts.push(L[i].trimEnd().slice(0, -2)); i++; }
        h += tex(parts.join('\n'), true); continue;
      }
      const hd = /^#{2,4}\s+(.*)$/.exec(l);
      if (hd) { h += `<h3>${inline(hd[1])}</h3>`; i++; continue; }
      if (l.includes('|') && isSep(L[i + 1])) {
        const head = cells(l); i += 2; const rows = [];
        while (i < L.length && L[i].includes('|') && L[i].trim()) rows.push(cells(L[i++]));
        h += `<table class="grid"><thead><tr>${head.map((c) => `<th>${inline(c)}</th>`).join('')}</tr></thead><tbody>${rows.map((r) => `<tr>${r.map((c) => `<td>${inline(c)}</td>`).join('')}</tr>`).join('')}</tbody></table>`;
        continue;
      }
      if (isList(l)) {
        const ordered = /^\s*\d/.test(l); const items = [];
        while (i < L.length && L[i].trim()) { if (isList(L[i])) items.push(L[i].replace(/^\s*([-*]|\d+[.)])\s+/, '')); else items[items.length - 1] += ' ' + L[i].trim(); i++; }
        h += `<${ordered ? 'ol' : 'ul'}>${items.map((x) => `<li>${inline(x)}</li>`).join('')}</${ordered ? 'ol' : 'ul'}>`;
        continue;
      }
      const para = [];
      while (i < L.length && L[i].trim() && !L[i].trim().startsWith('$$') && !/^#{2,4}\s/.test(L[i]) && !isList(L[i]) && !(L[i].includes('|') && isSep(L[i + 1]))) para.push(L[i++]);
      h += `<p>${para.map(inline).join('<br>')}</p>`;
    }
    return h;
  }

  return { esc, tex, md };
}
