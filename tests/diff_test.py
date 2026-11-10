"""Kiem thu doi chieu chuong trinh voi Python (so lon, SHAKE128) va sympy (nguyen to).

Chay tu thu muc tests/:  make
Hoac:                    python3 diff_test.py ./harness ../project_01_source/dh

In so ca dat theo tung phan; ham chua cai dat se hien la LOI.
"""
import hashlib
import random
import re
import subprocess
import sys
from collections import OrderedDict

from sympy import isprime

harness, dh = sys.argv[1], sys.argv[2]
rng = random.Random(20261111)

# Nhom Oakley 2 (RFC 2409): so nguyen to an toan 1024 bit.
OAKLEY2 = int(
    "FFFFFFFFFFFFFFFFC90FDAA22168C234C4C6628B80DC1CD129024E088A67CC74"
    "020BBEA63B139B22514A08798E3404DDEF9519B3CD3A431B302B0A6DF25F1437"
    "4FE1356D6D51C245E485B576625E7EC6F44C42E9A637ED6B0BFF5CB6F406B7ED"
    "EE386BFB5A899FA5AE9F24117C4B1FE649286651ECE65381FFFFFFFFFFFFFFFF", 16)
SAFE_PRIMES = [23, 1019, OAKLEY2]

GROUPS = OrderedDict([
    ("So lon (Long)", ["add", "sub", "mul", "div", "mod", "cmp", "shl", "shr", "dec", "fromdec",
                       "modsmall", "bitlen", "pow"]),
    ("Ngau nhien (Viet)", ["u64", "bits", "range"]),
    ("Nguyen to (Viet)", ["prime", "safeprime"]),
    ("Diffie-Hellman (Cao)", ["privkey", "generator", "valid"]),
])

cases = []  # (op, dong lenh, ham kiem tra ket qua)


def hx(v):
    return format(v, "x")


def exact(op, line, expected):
    cases.append((op, line, lambda out, e=expected: out == e))


def check(op, line, predicate):
    cases.append((op, line, predicate))


def values(out):
    return [int(x, 16) for x in out.split(",")] if out and not out.startswith("LOI") else None


def val(bits):
    """So co mau bit kho: nhieu limb 0, nhieu limb 0xFFFFFFFF, sat bien 2^32."""
    if bits <= 0:
        return 0
    kind = rng.randrange(6)
    if kind == 0:
        return rng.getrandbits(bits)
    if kind == 1:
        return (1 << bits) - 1
    if kind == 2:
        return 1 << (bits - 1)
    v = 0
    for _ in range((bits + 31) // 32):
        v = (v << 32) | rng.choice([0, 1, 0xFFFFFFFF, 0x80000000, 0x7FFFFFFF, 0xFFFFFFFE, rng.getrandbits(32)])
    return v & ((1 << bits) - 1)


# ---------------- So lon ----------------
sizes = [0, 1, 8, 31, 32, 33, 63, 64, 65, 96, 127, 128, 160, 256, 512, 513, 1024, 2048, 4096]
for _ in range(20000):
    a, b = val(rng.choice(sizes)), val(rng.choice(sizes))
    exact("add", f"add {hx(a)} {hx(b)}", hx(a + b))
    exact("mul", f"mul {hx(a)} {hx(b)}", hx(a * b))
    exact("cmp", f"cmp {hx(a)} {hx(b)}", str((a > b) - (a < b)))
    hi, lo = max(a, b), min(a, b)
    exact("sub", f"sub {hx(hi)} {hx(lo)}", hx(hi - lo))
    if b:
        exact("div", f"div {hx(a)} {hx(b)}", hx(a // b))
        exact("mod", f"mod {hx(a)} {hx(b)}", hx(a % b))
    s = rng.randrange(0, 200)
    exact("shl", f"shl {hx(a)} {s}", hx(a << s))
    exact("shr", f"shr {hx(a)} {s}", hx(a >> s))
    exact("dec", f"dec {hx(a)}", str(a))
    exact("fromdec", f"fromdec {a}", hx(a))
    exact("bitlen", f"bitlen {hx(a)}", str(a.bit_length()))
    d = rng.getrandbits(32) or 1
    exact("modsmall", f"modsmall {hx(a)} {hx(d)}", hx(a % d))
# Phep chia kho: so chia sat 2^k, so du sat bien, de ep buoc cong tra (D6) cua Knuth D
for _ in range(10000):
    n = rng.randint(2, 8)
    v = (rng.choice([0x80000000, 0x80000001, 0xFFFFFFFF]) << (32 * (n - 1))) + rng.choice([0, 1, 2, (1 << 32) - 1])
    u = (rng.getrandbits(32) | 1) * v + rng.choice([v - 1, 0, 1, v - 2])
    exact("div", f"div {hx(u)} {hx(v)}", hx(u // v))
    exact("mod", f"mod {hx(u)} {hx(v)}", hx(u % v))
# Truong hop bien va loi
check("sub", "sub 1 2", lambda out: out.startswith("LOI"))
check("div", "div 5 0", lambda out: out.startswith("LOI"))
check("fromdec", "fromdec 12a", lambda out: out.startswith("LOI"))
exact("pow", "pow 5 0 1", "0")
exact("pow", "pow 0 0 7", "1")
for _ in range(1500):
    m = val(rng.choice([1, 8, 32, 33, 64, 128, 512, 1024])) or 1
    b, e = val(rng.choice([8, 512, 1024])), val(rng.choice([0, 1, 16, 64, 512]))
    exact("pow", f"pow {hx(b)} {hx(e)} {hx(m)}", hx(pow(b, e, m)))

# ---------------- Ngau nhien ----------------
for _ in range(200):
    seed = rng.randbytes(rng.randint(1, 32))
    stream = hashlib.shake_128(seed).digest(8 * 25)
    expected = ",".join(hx(int.from_bytes(stream[8 * i:8 * i + 8], "little")) for i in range(25))
    exact("u64", f"u64 {seed.hex()} 25", expected)


def bits_ok(n):
    def ok(out):
        xs = values(out)
        if xs is None or len(xs) != 200 or any(x >= (1 << n) for x in xs):
            return False
        return len(set(xs)) == 2 if n == 1 else max(xs) >= (1 << (n - 1))
    return ok


for n in [1, 7, 8, 31, 32, 33, 64, 100, 512]:
    check("bits", f"bits {rng.randbytes(16).hex()} {n} 200", bits_ok(n))


def range_uniform(low, high, count):
    def ok(out):
        xs = values(out)
        if xs is None or len(xs) != count or any(not low <= x <= high for x in xs):
            return False
        span = high - low + 1
        if span <= 32:
            # Moi gia tri xuat hien gan count/span lan (cach trung binh qua 5 do lech chuan thi coi la sai).
            expect = count / span
            margin = 5 * (expect * (1 - 1 / span)) ** 0.5
            return all(abs(xs.count(low + k) - expect) <= margin for k in range(span))
        return True
    return ok


check("range", f"range {rng.randbytes(16).hex()} 0 13 4000", range_uniform(0, 19, 4000))
check("range", f"range {rng.randbytes(16).hex()} 2 15 2000", range_uniform(2, 21, 2000))
check("range", f"range {rng.randbytes(16).hex()} 7 7 50", range_uniform(7, 7, 50))
check("range", f"range {rng.randbytes(16).hex()} 2 {hx(OAKLEY2 - 2)} 300", range_uniform(2, OAKLEY2 - 2, 300))
check("range", f"range {rng.randbytes(16).hex()} 9 3 1", lambda out: out.startswith("LOI"))

# ---------------- Nguyen to ----------------
for _ in range(600):
    n = rng.getrandbits(rng.choice([8, 16, 24, 40, 64, 128, 256]))
    exact("prime", f"prime {rng.randbytes(16).hex()} {hx(n)}", "1" if isprime(n) else "0")
for n in [0, 1, 2, 3, 4, 5, 561, 1105, 1729, 41041, 825265, 321197185, 3215031751,
          3825123056546413051, 318665857834031151167461, OAKLEY2, (OAKLEY2 - 1) // 2, (1 << 521) - 1, (1 << 523) - 1]:
    exact("prime", f"prime {rng.randbytes(16).hex()} {hx(n)}", "1" if isprime(n) else "0")


def safe_prime_ok(bits):
    def ok(out):
        xs = values(out)
        return xs is not None and xs[0].bit_length() == bits and isprime(xs[0]) and isprime((xs[0] - 1) // 2)
    return ok


for bits in [64, 128, 256]:
    for _ in range(3):
        check("safeprime", f"safeprime {rng.randbytes(16).hex()} {bits}", safe_prime_ok(bits))

# ---------------- Diffie-Hellman ----------------
for p in SAFE_PRIMES:
    count = 2000 if p < 100 else 200
    check("privkey", f"privkey {rng.randbytes(16).hex()} {hx(p)} {count}", range_uniform(2, p - 2, count))
    for _ in range(5):
        q = (p - 1) // 2
        check("generator", f"generator {rng.randbytes(16).hex()} {hx(p)}",
              lambda out, p=p, q=q: (values(out) is not None and 2 <= values(out)[0] <= p - 2
                                     and pow(values(out)[0], q, p) == 1))
    q = (p - 1) // 2
    for x in [0, 1, 2, 3, 4, p - 2, p - 1, p, p + 1] + [rng.randrange(0, p + 5) for _ in range(30)]:
        exact("valid", f"valid {hx(x)} {hx(p)}", "1" if 2 <= x <= p - 2 and pow(x, q, p) == 1 else "0")

# ---------------- Chay va tong hop ----------------
proc = subprocess.run([harness], input="\n".join(c[1] for c in cases) + "\n", capture_output=True, text=True)
outputs = proc.stdout.split("\n")
if len(outputs) - 1 != len(cases):
    print(f"harness tra ve {len(outputs) - 1} dong cho {len(cases)} ca (co the bi crash). stderr: {proc.stderr[-500:]}")
    sys.exit(1)

stats = {}
for (op, line, ok), out in zip(cases, outputs):
    s = stats.setdefault(op, {"total": 0, "pass": 0, "examples": []})
    s["total"] += 1
    if ok(out):
        s["pass"] += 1
    elif len(s["examples"]) < 2:
        s["examples"].append((line[:110], out[:110]))

failed = False
for group, ops in GROUPS.items():
    passed = sum(stats[o]["pass"] for o in ops)
    total = sum(stats[o]["total"] for o in ops)
    print(f"\n== {group}: dat {passed}/{total}")
    for o in ops:
        s = stats[o]
        mark = "OK " if s["pass"] == s["total"] else "SAI"
        print(f"  [{mark}] {o:<10} {s['pass']}/{s['total']}")
        for line, out in s["examples"]:
            print(f"         vao: {line}\n         ra:  {out}")
    failed = failed or passed != total

# ---------------- Dau cuoi: chuong trinh dh ----------------
print("\n== Dau cuoi (Cao)")


def run_dh(*args):
    return subprocess.run([dh, *args], capture_output=True)


def end_to_end(bits):
    proc = run_dh("--bits", str(bits), "--hex", "--show-private")
    text = proc.stdout.decode("utf-8", "replace")
    if proc.returncode != 0:
        return f"ma thoat {proc.returncode}: {proc.stderr.decode('utf-8', 'replace').strip()[:150]}"

    def get(name):
        m = re.search(rf"^{name}\b[^\n]*= *0x([0-9a-f]+)", text, re.M)
        return int(m.group(1), 16) if m else None

    p, g, a, b, A, B = get("p"), get("g"), get("a"), get("b"), get("A"), get("B")
    secrets = [int(s, 16) for s in re.findall(r"nhận được: 0x([0-9a-f]+)", text)]
    if None in (p, g, a, b, A, B) or len(secrets) != 2:
        return "khong doc duoc dau ra"
    q = (p - 1) // 2
    checks = [
        (p.bit_length() == bits, "p khong du so bit"),
        (isprime(p) and isprime(q), "p hoac (p-1)/2 khong nguyen to"),
        (pow(g, q, p) == 1 and 2 <= g <= p - 2, "g khong thuoc nhom con bac q"),
        (2 <= a <= p - 2 and 2 <= b <= p - 2, "khoa rieng ngoai [2, p-2]"),
        (A == pow(g, a, p) and B == pow(g, b, p), "A hoac B sai"),
        (secrets[0] == secrets[1] == pow(g, a * b, p), "bi mat chung sai"),
        ("Đúng" in text, "khong in ket qua xac minh"),
    ]
    errors = [msg for ok, msg in checks if not ok]
    return "; ".join(errors) if errors else None


e2e_total, e2e_pass = 0, 0
for bits in [512, 512, 512, 1024]:
    e2e_total += 1
    err = end_to_end(bits)
    print(f"  [{'OK ' if err is None else 'SAI'}] --bits {bits}" + ("" if err is None else f": {err}"))
    e2e_pass += err is None

e2e_total += 1
runs = [run_dh("--seed", "00112233", "--hex") for _ in range(2)]
outs = ["\n".join(l for l in r.stdout.decode("utf-8", "replace").splitlines() if "Hoàn tất" not in l) for r in runs]
same = runs[0].returncode == 0 and outs[0] == outs[1]
print(f"  [{'OK ' if same else 'SAI'}] --seed cho ket qua lap lai")
e2e_pass += same

e2e_total += 1
bad_arg = run_dh("--bits", "256").returncode == 2
print(f"  [{'OK ' if bad_arg else 'SAI'}] tu choi --bits 256 (ma thoat 2)")
e2e_pass += bad_arg

print(f"  dat {e2e_pass}/{e2e_total}")
failed = failed or e2e_pass != e2e_total
print("\nKET QUA:", "TAT CA DAT" if not failed else "CON CA SAI")
sys.exit(1 if failed else 0)
