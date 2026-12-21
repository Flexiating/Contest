"""Sinh SQL dua de KSCL HSGQG 2026-2027 ngay 2 len site (Supabase). Chay: python3 -I tools/make_sql.py <thu muc ra>

01_setup.sql: nguon, 3 bai, de, cau hinh cham (chua bat), subtask, ky thi nhap.
01b_statements.sql: chi cap nhat noi dung de cho cac bai da co.
NN_tests_<bai>.sql: test, moi file duoi 1,9 MB (API Supabase tu choi lenh khoang 2 MB tro len).
Test lay tu <bai>/tests/subK/NN.inp|.out (sinh bang gen_tests.py cua tung bai).
"""
import json, sys, pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent
OUT = pathlib.Path(sys.argv[1]); OUT.mkdir(parents=True, exist_ok=True)
BAI = ["Bai4_shoesort", "Bai5_confer", "Bai6_majvote"]
SITE = "https://staging.minhfxb-cp.pages.dev"
CONTEST = "kscl-hsgqg-2026-2027-ngay-2"
TITLE = "KSCL HSGQG 2026-2027 - Ngày thi thứ hai"
MAX_SUBMISSIONS = 10
SRC = "kscl-hsgqg"

def dq(text, tag):
    assert f"${tag}$" not in text
    return f"${tag}${text}${tag}$"

def tests(bai):
    out = []
    for f in sorted((ROOT / bai / "tests").glob("sub*/*.inp")):
        out.append((int(f.stem), int(f.parent.name[3:]), f.read_text(), f.with_suffix(".out").read_text()))
    out.sort()
    assert [t[0] for t in out] == list(range(1, 51)), bai
    return out

NOTE = "Lời giải đã đối chiếu với lời giải trâu; test sinh bằng gen_tests.py và chạy chéo các subtask."
PERM = "Đề do quản trị viên của đội cung cấp để tổ chức kỳ thi nội bộ."
sql = ["do $setup$", "declare v_src uuid; v_p uuid; v_c uuid;", "begin",
       "insert into public.problem_sources (slug, name, source_type, country, attribution_requirements, redistribution_policy, notes)",
       f"  values ('{SRC}', 'KSCL HSGQG — Kỳ thi khảo sát chất lượng học sinh giỏi quốc gia môn Tin học', 'other', 'VN',",
       "    'Đề kỳ thi KSCL HSGQG môn Tin học. Ghi rõ tên kỳ thi khi dùng lại.', 'unknown', 'Đề do quản trị viên của đội cung cấp, chỉ dùng cho kỳ thi nội bộ.')",
       "  on conflict (slug) do nothing;",
       f"select id into v_src from public.problem_sources where slug = '{SRC}';",
       "insert into public.play_contests (slug, title, description, starts_at, ends_at, status, penalty_minutes, allow_hints, feedback_mode, kind, code_scoring, max_submissions, is_rated)",
       f"  values ('{CONTEST}', {dq(TITLE, 't')}, {dq((ROOT / 'de' / 'contest.md').read_text().strip(), 'cd')},",
       f"    '2027-01-25 08:00+07', '2027-01-25 11:00+07', 'draft', 0, false, 'verdict_only', 'code', 'oi', {MAX_SUBMISSIONS}, false)",
       "  returning id into v_c;"]
for i, b in enumerate(BAI):
    d = ROOT / "de" / b; m = json.loads((d / "meta.json").read_text())
    samples = []
    ts = {t[0]: t for t in tests(b)}
    for s in json.loads((d / "samples.json").read_text()):
        t = ts[s["test"]]; samples.append({"input": t[2], "output": t[3], "explanation": s["explanation"]})
    sql += [
        "insert into public.problems (slug, title, description, source_id, source_problem_id, original_url, time_limit_ms, memory_limit_mb, constraints,",
        "    statement_language, visibility_status, verification_status, verification_notes)",
        f"  values ('{m['slug']}', {dq(m['title'], 't')}, {dq('Bài ' + m['label'] + ' của kỳ thi KSCL HSGQG 2026-2027, ngày thi thứ hai (' + m['code'] + ').', 't')}, v_src, 'KSCL-2026-2027-N2-{m['code']}',",
        f"    '{SITE}/contests/{CONTEST}', {m['time_limit_ms']}, {m['memory_limit_mb']}, {dq(json.dumps(m['constraints'], ensure_ascii=False), 'j')}::jsonb,",
        f"    'vi', 'published', 'source_reported', {dq(NOTE, 't')})",
        "  returning id into v_p;",
        "insert into public.problem_statements (problem_id, language, body_md, input_md, output_md, notes_md, samples, content_origin, permission_note, verification_status, verification_notes, reviewed_at)",
        f"  values (v_p, 'vi', {dq((d / 'body.md').read_text().strip(), 'b')}, {dq((d / 'input.md').read_text().strip(), 'b')}, {dq((d / 'output.md').read_text().strip(), 'b')},",
        f"    {dq((d / 'notes.md').read_text().strip(), 'b')}, {dq(json.dumps(samples, ensure_ascii=False), 'j')}::jsonb, 'permission', {dq(PERM, 't')}, 'verified', {dq(NOTE, 't')}, now());",
        f"insert into public.problem_judge (problem_id, enabled, checker) values (v_p, false, '{m['checker']}');",
        "insert into public.judge_subtasks (problem_id, subtask, points) values " + ", ".join(f"(v_p, {k + 1}, {pt})" for k, pt in enumerate(m["points"])) + ";",
        f"insert into public.play_contest_problems (contest_id, problem_id, label, position) values (v_c, v_p, '{m['label']}', {i + 1});",
    ]
sql += ["end", "$setup$;"]
(OUT / "01_setup.sql").write_text("\n".join(sql) + "\n")

# 01b_statements.sql: chi cap nhat de (body, input, output, notes, samples) cho cac bai da tao.
upd = ["do $upd$", "begin"]
for b in BAI:
    d = ROOT / "de" / b; m = json.loads((d / "meta.json").read_text())
    ts = {t[0]: t for t in tests(b)}
    samples = [{"input": ts[s["test"]][2], "output": ts[s["test"]][3], "explanation": s["explanation"]} for s in json.loads((d / "samples.json").read_text())]
    upd += [f"update public.problem_statements st set body_md = {dq((d / 'body.md').read_text().strip(), 'b')}, input_md = {dq((d / 'input.md').read_text().strip(), 'b')},",
            f"  output_md = {dq((d / 'output.md').read_text().strip(), 'b')}, notes_md = {dq((d / 'notes.md').read_text().strip(), 'b')},",
            f"  samples = {dq(json.dumps(samples, ensure_ascii=False), 'j')}::jsonb",
            f"  from public.problems p where st.problem_id = p.id and p.slug = '{m['slug']}' and st.language = 'vi';",
            f"if not found then raise exception 'no statement for {m['slug']}'; end if;"]
upd += ["end", "$upd$;"]
(OUT / "01b_statements.sql").write_text("\n".join(upd) + "\n")

LIMIT = 1_900_000
n = 1
for b in BAI:
    slug = json.loads((ROOT / "de" / b / "meta.json").read_text())["slug"]
    samples = {s["test"] for s in json.loads((ROOT / "de" / b / "samples.json").read_text())}
    chunk, size = [], 0
    def flush():
        global n
        if not chunk: return
        n += 1
        rows = ",\n".join(f"({pos}, {sub}, {'true' if pos in samples else 'false'}, '{inp}', '{out}')" for pos, sub, inp, out in chunk)
        (OUT / f"{n:02d}_tests_{b}.sql").write_text(
            "insert into public.judge_tests (problem_id, position, subtask, is_sample, input, output)\n"
            f"select p.id, v.position, v.subtask::smallint, v.is_sample, v.input, v.output from public.problems p,\n(values {rows}) as v(position, subtask, is_sample, input, output)\n"
            f"where p.slug = '{slug}';\n")
        chunk.clear()
    for pos, sub, inp, out in tests(b):
        assert "'" not in inp + out
        if len(inp) + len(out) > LIMIT:  # qua lon cho mot lenh: chen phan dau, roi noi tung phan bang update
            flush(); size = 0
            parts = [("input", inp[i:i + LIMIT]) for i in range(0, len(inp), LIMIT)] + [("output", out[i:i + LIMIT]) for i in range(0, len(out), LIMIT)]
            n += 1
            (OUT / f"{n:02d}_tests_{b}.sql").write_text(
                "insert into public.judge_tests (problem_id, position, subtask, is_sample, input, output)\n"
                f"select p.id, {pos}, {sub}, {'true' if pos in samples else 'false'}, '{parts[0][1]}', '' from public.problems p where p.slug = '{slug}';\n")
            for col, piece in parts[1:]:
                n += 1
                (OUT / f"{n:02d}_tests_{b}.sql").write_text(
                    f"update public.judge_tests t set {col} = t.{col} || '{piece}' from public.problems p where t.problem_id = p.id and p.slug = '{slug}' and t.position = {pos};\n")
            continue
        if size + len(inp) + len(out) > LIMIT: flush(); size = 0
        chunk.append((pos, sub, inp, out)); size += len(inp) + len(out)
    flush()
print("files:", sorted(p.name for p in OUT.iterdir()))
