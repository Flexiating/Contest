"""Phan dung chung cua tools/make_sql.py trong tung thu muc ky thi: doc test va ghi cac file NN_tests_<bai>.sql."""
import json

def tests(root, bai):
    out = []
    for f in sorted((root / bai / "tests").glob("sub*/*.inp")):
        out.append((int(f.stem), int(f.parent.name[3:]), f.read_text(), f.with_suffix(".out").read_text()))
    out.sort()
    assert [t[0] for t in out] == list(range(1, 51)), bai
    return out

LIMIT = 1_900_000

def write_tests(root, out_dir, bais):
    n = 1
    for b in bais:
        slug = json.loads((root / "de" / b / "meta.json").read_text())["slug"]
        samples = {s["test"] for s in json.loads((root / "de" / b / "samples.json").read_text())}
        chunk, size = [], 0
        def flush():
            nonlocal n
            if not chunk: return
            n += 1
            rows = ",\n".join(f"({pos}, {sub}, {'true' if pos in samples else 'false'}, '{inp}', '{out}')" for pos, sub, inp, out in chunk)
            (out_dir / f"{n:02d}_tests_{b}.sql").write_text(
                "insert into public.judge_tests (problem_id, position, subtask, is_sample, input, output)\n"
                f"select p.id, v.position, v.subtask::smallint, v.is_sample, v.input, v.output from public.problems p,\n(values {rows}) as v(position, subtask, is_sample, input, output)\n"
                f"where p.slug = '{slug}';\n")
            chunk.clear()
        for pos, sub, inp, out in tests(root, b):
            assert "'" not in inp + out
            if len(inp) + len(out) > LIMIT:  # qua lon cho mot lenh: chen phan dau, roi noi tung phan bang update
                flush(); size = 0
                parts = [("input", inp[i:i + LIMIT]) for i in range(0, len(inp), LIMIT)] + [("output", out[i:i + LIMIT]) for i in range(0, len(out), LIMIT)]
                n += 1
                (out_dir / f"{n:02d}_tests_{b}.sql").write_text(
                    "insert into public.judge_tests (problem_id, position, subtask, is_sample, input, output)\n"
                    f"select p.id, {pos}, {sub}, {'true' if pos in samples else 'false'}, '{parts[0][1]}', '' from public.problems p where p.slug = '{slug}';\n")
                for col, piece in parts[1:]:
                    n += 1
                    (out_dir / f"{n:02d}_tests_{b}.sql").write_text(
                        f"update public.judge_tests t set {col} = t.{col} || '{piece}' from public.problems p where t.problem_id = p.id and p.slug = '{slug}' and t.position = {pos};\n")
                continue
            if size + len(inp) + len(out) > LIMIT: flush(); size = 0
            chunk.append((pos, sub, inp, out)); size += len(inp) + len(out)
        flush()
    print("files:", sorted(p.name for p in out_dir.iterdir()))
