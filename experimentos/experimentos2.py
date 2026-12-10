# Experimentos complementares (altura, largura da faixa, poderes distintos, fila).
# Uso: python3 experimentos2.py <caminho do tp2.out> <pasta de resultados>
import bisect, math, os, random, sys
sys.argv = sys.argv[:3]
from experimentos import roda, repete, media, salva, cliente, OUT


def exp_altura():
    res = []
    for chaves, faixa in (("muitas", 500000), ("poucas", 10)):
        rnd = random.Random(11)
        L = ["E A", "A f", "A m"] + [cliente(rnd, faixa)[0] for _ in range(200000)]
        rows = roda(L)
        rot = 0
        for i, r in enumerate(rows[3:], start=1):
            rot += int(r["rot_avl"])
            if i % 2000 == 0 or i in (10, 100, 500, 1000):
                res.append([chaves, i, r["altura"], round(rot / i, 4)])
    salva("altura.csv", ["chaves", "n", "altura", "rotacoes_por_insercao"], res)
    print("altura ok", flush=True)


def exp_largura():
    res = []
    N = 100000
    rnd = random.Random(5)
    base = ["A f", "A m"]
    poderes = []
    for _ in range(N):
        l, p = cliente(rnd, 500000); base.append(l); poderes.append(p)
    ordem = sorted(poderes)
    G = len(set(poderes))
    for w in (1, 10, 100, 1000, 10000, 30000, 100000, 300000, 1000000):
        q = 200 if w <= 100000 else 40
        consultas, ks = [], []
        for _ in range(q):
            a = rnd.randint(-10**6, 10**6)
            consultas.append(f"BF {a} {a + w}")
            ks.append(bisect.bisect_right(ordem, a + w) - bisect.bisect_left(ordem, a))
        for modo in "AH":
            L = [f"E {modo}"] + base + consultas
            T = ["x"] * (1 + len(base)) + ["BF"] * q
            rows, tempo = repete(L, T)
            comp = media(rows, T, "BF", "comp_avl") + media(rows, T, "BF", "comp_hash")
            res.append([w, modo, round(tempo["BF"]), round(comp, 1), round(sum(ks) / q, 1), G])
        print("largura", w, flush=True)
    salva("largura.csv", ["largura", "modo", "tempo_ns", "comparacoes", "k_medio", "G"], res)


def exp_chaves():
    res = []
    N = 100000
    for faixa in (1, 5, 50, 500, 5000, 50000, 500000):
        for modo in "AH":
            rnd = random.Random(9)
            L, T, poderes = [f"E {modo}", "A f", "A m"], ["E0", "A", "A"], []
            for _ in range(N):
                l, p = cliente(rnd, faixa); L.append(l); T.append("C"); poderes.append(p)
            distintos = sorted(set(poderes))
            for _ in range(300):
                L.append(f"BP {rnd.choice(distintos)}"); T.append("BP")
            ids = list(range(N)); rnd.shuffle(ids)
            for i in ids[: N // 2]:
                L.append(f"D {i}"); T.append("D")
            rows, tempo = repete(L, T)
            ultC = max(i for i, t in enumerate(T) if t == "C")
            res.append([faixa, len(distintos), modo, round(tempo["C"]), round(tempo["D"]),
                        round(tempo["BP"]), round(media(rows, T, "C", "rot_avl"), 3),
                        rows[ultC]["altura"], rows[ultC]["bytes_indice"]])
        print("chaves", faixa, flush=True)
    salva("chaves.csv", ["faixa_atributo", "G", "modo", "ns_C", "ns_D", "ns_BP",
                         "rot_por_C", "altura", "bytes_indice"], res)


def exp_fila():
    res = []
    for f in (1000, 10000, 100000, 300000):
        rnd = random.Random(f)
        L, T = ["E A", "A f"], ["E0", "A"]
        L += ["C c 0"] * 1000; T += ["base"] * 1000
        for _ in range(f):
            L.append(f"F {rnd.randrange(1000)} {rnd.randint(0, 1000)}"); T.append("F")
        lotes = 50
        for _ in range(lotes):
            L.append("Z 100"); T.append("Z")
        rows, tempo = repete(L, T)
        res.append([f, round(tempo["F"]), round(tempo["Z"] / 100), round(math.log2(f), 2)])
        print("fila", f, flush=True)
    salva("fila.csv", ["tamanho_fila", "ns_por_F", "ns_por_atendimento", "log2_f"], res)


if __name__ == "__main__":
    import experimentos
    experimentos.BIN = sys.argv[1]
    experimentos.OUT = sys.argv[2]
    qual = os.environ.get("QUAL", "todos")
    for nome, fn in (("altura", exp_altura), ("largura", exp_largura), ("chaves", exp_chaves), ("fila", exp_fila)):
        if qual in ("todos", nome):
            fn()
