"""Kiem thu doi chieu main.cpp voi Python (so lon), sympy (nguyen to), cryptography (ChaCha20).

Chay: python tests/diff_test.py <harness.exe> <dh.exe>
"""
import random
import re
import subprocess
import sys

from cryptography.hazmat.primitives.ciphers import Cipher, algorithms
from sympy import isprime

harness, dh = sys.argv[1], sys.argv[2]
rng = random.Random(20261101)


def val(bits):
    """So co mau bit kho: nhieu limb 0, nhieu limb 0xFFFFFFFF, sat bien 2^32."""
    if bits <= 0:
        return 0
    kind = rng.randrange(6)
    limbs = (bits + 31) // 32
    if kind == 0:
        return rng.getrandbits(bits)
    if kind == 1:
        return (1 << bits) - 1
    if kind == 2:
        return 1 << (bits - 1)
    v = 0
    for _ in range(limbs):
        v = (v << 32) | rng.choice([0, 1, 0xFFFFFFFF, 0x80000000, 0x7FFFFFFF, 0xFFFFFFFE, rng.getrandbits(32)])
    return v & ((1 << bits) - 1)


cases = []


def add(op, args, expected):
    cases.append((op + " " + " ".join(args), expected))


def hx(v):
    return format(v, "x")


sizes = [1, 8, 31, 32, 33, 63, 64, 65, 96, 127, 128, 160, 256, 512, 513, 1024, 2048, 4096]
for _ in range(30000):
    a, b = val(rng.choice(sizes)), val(rng.choice(sizes))
    add("add", [hx(a), hx(b)], hx(a + b))
    add("mul", [hx(a), hx(b)], hx(a * b))
    add("cmp", [hx(a), hx(b)], str((a > b) - (a < b)))
    hi, lo = max(a, b), min(a, b)
    add("sub", [hx(hi), hx(lo)], hx(hi - lo))
    if b:
        add("div", [hx(a), hx(b)], hx(a // b))
        add("mod", [hx(a), hx(b)], hx(a % b))
    s = rng.randrange(0, 200)
    add("shl", [hx(a), hx(s)], hx(a << s))
    add("shr", [hx(a), hx(s)], hx(a >> s))
    add("dec", [hx(a), "0"], str(a))
    add("fromdec", ["0", str(a)], hx(a))

# Bo chia kho: so chia sat 2^k, so du sat bien, de ep buoc cong tra (D6) cua Knuth D
for _ in range(20000):
    n = rng.randint(2, 8)
    v = (rng.choice([0x80000000, 0x80000001, 0xFFFFFFFF]) << (32 * (n - 1))) + rng.choice([0, 1, 2, (1 << 32) - 1])
    q = rng.getrandbits(32) | 1
    u = q * v + rng.choice([v - 1, 0, 1, v - 2])
    add("div", [hx(u), hx(v)], hx(u // v))
    add("mod", [hx(u), hx(v)], hx(u % v))

for _ in range(3000):
    bits = rng.choice([8, 32, 33, 64, 65, 128, 256, 512, 768, 1024])
    m = val(bits) or 1
    b, e = val(rng.choice([8, 512, 1024])), val(rng.choice([1, 16, 64, 256, 512]))
    if rng.randrange(10) == 0:
        e = 0
    add("pow", [hx(b), hx(e), hx(m)], hx(pow(b, e, m)))
    if bits <= 256:
        add("powb", [hx(b), hx(e), hx(m)], hx(pow(b, e, m)))

for _ in range(1500):
    n = rng.getrandbits(rng.choice([8, 16, 24, 40, 64, 128, 256])) | 1
    add("prime", [hx(n), "0"], "1" if isprime(n) else "0")
# Carmichael va gia nguyen to manh ke ca voi nhieu co so nho
for n in [561, 1105, 1729, 41041, 825265, 321197185, 3215031751, 3825123056546413051,
          318665857834031151167461]:
    add("prime", [hx(n), "0"], "0")

for _ in range(5000):
    key, nonce = rng.randbytes(32), rng.randbytes(12)
    counter = rng.getrandbits(32)
    enc = Cipher(algorithms.ChaCha20(key, counter.to_bytes(4, "little") + nonce), None).encryptor()
    add("chacha", [key.hex(), hx(counter), nonce.hex()], enc.update(b"\0" * 64).hex())

out = subprocess.run([harness], input="\n".join(c[0] for c in cases) + "\n",
                     capture_output=True, text=True, check=True).stdout.split("\n")
fails = [(c, o) for c, o in zip(cases, out) if c[1] != o]
ops = {}
for c, _ in cases:
    name = c.split()[0]
    ops[name] = ops.get(name, 0) + 1
print("so ca theo phep toan:", ops)
print("tong:", len(cases), "dau ra:", len(out) - 1, "sai:", len(fails))
for (c, e), o in fails[:5]:
    print("SAI", c[:200], "ky vong", e[:80], "nhan", o[:80])

# Kiem tra dau cuoi chuong trinh that bang sympy
bad = 0
total = 0
for bits, runs in ((512, 20), (1024, 3)):
    for _ in range(runs):
        total += 1
        text = subprocess.run([dh, "--bits", str(bits), "--hex", "--show-private"],
                              capture_output=True, check=True).stdout.decode("utf-8")

        def get(name):
            return int(re.search(rf"^{name}\b[^\n]*= *0x([0-9a-f]+)", text, re.M).group(1), 16)

        p, g, a, b, A, B = get("p"), get("g"), get("a"), get("b"), get("A"), get("B")
        q = (p - 1) // 2
        s = re.findall(r"nhận được: 0x([0-9a-f]+)", text)
        ok = (p.bit_length() == bits and isprime(p) and isprime(q)
              and pow(g, q, p) == 1 and g not in (1, p - 1)
              and 2 <= a <= p - 2 and 2 <= b <= p - 2
              and A == pow(g, a, p) and B == pow(g, b, p)
              and len(s) == 2 and int(s[0], 16) == int(s[1], 16) == pow(g, a * b, p)
              and "Đúng" in text)
        if not ok:
            bad += 1
            print("DAU CUOI SAI", bits, text)
print("dau cuoi:", total, "lan chay, sai:", bad)
sys.exit(1 if fails or bad or len(out) - 1 != len(cases) else 0)
