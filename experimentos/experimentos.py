# Gera as entradas dos experimentos, roda o tp2.out com --stats e salva CSVs.
# Uso: python3 experimentos.py <caminho do tp2.out> <pasta de resultados>
import csv, io, os, random, statistics, subprocess, sys

BIN, OUT = sys.argv[1], sys.argv[2]
os.makedirs(OUT, exist_ok=True)
REP = 3


def roda(linhas, extra=()):
    entrada = ("\n".join(linhas) + "\n").encode()
    p = subprocess.run([BIN, "--stats", *extra], input=entrada,
                       stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, check=True)
    return list(csv.DictReader(io.StringIO(p.stderr.decode())))


def media(rows, tags, tag, campo):
    v = [float(r[campo]) for r, t in zip(rows, tags) if t == tag]
    return statistics.mean(v) if v else 0.0


def repete(linhas, tags, extra=()):
    # roda REP vezes; tempo = mediana das medias, contadores vem da ultima (sao deterministicos)
    tempos = {}
    for _ in range(REP):
        rows = roda(linhas, extra)
        for t in set(tags):
            tempos.setdefault(t, []).append(media(rows, tags, t, "tempo_ns"))
    return rows, {t: statistics.median(v) for t, v in tempos.items()}


def salva(nome, cab, linhas):
    with open(os.path.join(OUT, nome), "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(cab)
        w.writerows(linhas)


def cliente(rnd, faixa):
    a, b = rnd.randint(-faixa, faixa), rnd.randint(-faixa, faixa)
    return f"C c 2 0 {a} 1 {b}", a + b


# ---------- 1) AVL x Hash por operacao, varios N, e custo da migracao ----------
def exp_escala():
    res = []
    for N in (10000, 50000, 100000, 200000):
        for modo in "AH":
            rnd = random.Random(N)
            L, T, poderes = [f"E {modo}", "A f", "A m"], ["E0", "A", "A"], []
            for _ in range(N):
                l, p = cliente(rnd, 500000)
                L.append(l); T.append("C"); poderes.append(p)
            for i in range(2000):
                p = rnd.choice(poderes) if i % 2 == 0 else rnd.randint(-10**6, 10**6)
                L.append(f"BP {p}"); T.append("BP")
            for _ in range(300):
                a = rnd.randint(-10**6, 10**6); L.append(f"BF {a} {a + 100}"); T.append("BF_estreita")
            for _ in range(100):
                a = rnd.randint(-10**6, 10**6); L.append(f"BF {a} {a + 100000}"); T.append("BF_larga")
            ids = list(range(N)); rnd.shuffle(ids)
            for i in ids[: N // 2]:
                L.append(f"D {i}"); T.append("D")
            L.append("E H" if modo == "A" else "E A"); T.append("migracao")
            rows, tempo = repete(L, T)
            ultC = max(i for i, t in enumerate(T) if t == "C")
            comp = lambda t: media(rows, T, t, "comp_avl") + media(rows, T, t, "comp_hash")
            for op in ("C", "D", "BP", "BF_estreita", "BF_larga", "migracao"):
                res.append([N, modo, op, round(tempo[op]), round(comp(op), 2),
                            round(media(rows, T, op, "rot_avl"), 3),
                            sum(int(r["colisoes"]) for r, t in zip(rows, T) if t == "C"),
                            rows[ultC]["altura"], rows[ultC]["grupos"], rows[ultC]["baldes"],
                            rows[ultC]["bytes_indice"]])
            print("escala", N, modo, flush=True)
    salva("escala.csv", ["N", "modo", "op", "tempo_ns", "comparacoes", "rotacoes",
                         "colisoes_total", "altura", "grupos", "baldes", "bytes_indice"], res)


# ---------- 2) Rotatividade e numero de chaves distintas ----------
def exp_rotatividade():
    res = []
    N = 100000
    for chaves, faixa in (("muitas", 500000), ("poucas", 10)):
        for carga in ("so_entra", "entra_e_sai"):
            for modo in "AH":
                rnd = random.Random(7)
                L, T, ativos, nc = [f"E {modo}", "A f", "A m"], ["E0", "A", "A"], [], 0
                if carga == "so_entra":
                    for _ in range(N):
                        L.append(cliente(rnd, faixa)[0]); T.append("C"); ativos.append(nc); nc += 1
                else:
                    for _ in range(N // 10):
                        L.append(cliente(rnd, faixa)[0]); T.append("C_aquec"); ativos.append(nc); nc += 1
                    for i in range(N - N // 10):
                        if i % 2 == 0:
                            L.append(cliente(rnd, faixa)[0]); T.append("C"); ativos.append(nc); nc += 1
                        else:
                            k = rnd.randrange(len(ativos)); ativos[k], ativos[-1] = ativos[-1], ativos[k]
                            L.append(f"D {ativos.pop()}"); T.append("D")
                rows, tempo = repete(L, T)
                for op in ("C", "D"):
                    if op in tempo:
                        res.append([chaves, carga, modo, op, round(tempo[op]),
                                    round(media(rows, T, op, "comp_avl") + media(rows, T, op, "comp_hash"), 2),
                                    round(media(rows, T, op, "rot_avl"), 3), rows[-1]["altura"],
                                    rows[-1]["grupos"]])
                print("rotatividade", chaves, carga, modo, flush=True)
    salva("rotatividade.csv", ["chaves", "carga", "modo", "op", "tempo_ns", "comparacoes",
                               "rotacoes", "altura_final", "grupos_final"], res)


# ---------- 3) Perfis de carga ----------
def exp_perfis():
    res = []
    for perfil, p_upd in (("atualizacoes", 0.8), ("consultas", 0.2)):
        for modo in "AH":
            rnd = random.Random(3)
            L, T = [f"E {modo}", "A f", "A m"], ["E0", "A", "A"]
            base, R = 20000, 2000
            for _ in range(base):
                L.append(cliente(rnd, 500000)[0]); T.append("base")
            for _ in range(R):
                L.append("R r"); T.append("base")
            pares = set()
            while len(pares) < 2 * R:
                a, b = rnd.sample(range(R), 2); pares.add((min(a, b), max(a, b)))
            for a, b in pares:
                L.append(f"T {a} {b} {rnd.randint(1, 9)}"); T.append("base")
            ativos = list(range(1000, base)); nc = base  # 0..999 so entram na fila, nunca saem
            for _ in range(100000):
                if rnd.random() < p_upd:
                    r = rnd.random()
                    if r < 0.4:
                        L.append(cliente(rnd, 500000)[0]); T.append("C"); ativos.append(nc); nc += 1
                    elif r < 0.75 and ativos:
                        k = rnd.randrange(len(ativos)); ativos[k], ativos[-1] = ativos[-1], ativos[k]
                        L.append(f"D {ativos.pop()}"); T.append("D")
                    else:
                        L.append(f"F {rnd.randrange(1000)} {rnd.randint(0, 100)}"); T.append("F")
                else:
                    r = rnd.random()
                    if r < 0.4:
                        L.append(f"BP {rnd.randint(-10**6, 10**6)}"); T.append("BP")
                    elif r < 0.7:
                        a = rnd.randint(-10**6, 10**6); w = rnd.choice((100, 50000))
                        L.append(f"BF {a} {a + w}"); T.append("BF")
                    else:
                        L.append(f"CC {rnd.randrange(R)} {rnd.randrange(R)}"); T.append("CC")
                if rnd.random() < 0.02:
                    L.append("Z 50"); T.append("Z")
            rows, tempo = repete(L, T)
            cont = {t: T.count(t) for t in set(T)}
            total_ms = sum(tempo[t] * cont[t] for t in tempo if t not in ("base", "E0", "A")) / 1e6
            linha = [perfil, modo, round(total_ms, 2)]
            for op in ("C", "D", "F", "BP", "BF", "CC", "Z"):
                linha += [cont.get(op, 0), round(tempo.get(op, 0))]
            res.append(linha)
            print("perfil", perfil, modo, flush=True)
    cab = ["perfil", "modo", "total_ms"]
    for op in ("C", "D", "F", "BP", "BF", "CC", "Z"):
        cab += [f"n_{op}", f"ns_{op}"]
    salva("perfis.csv", cab, res)


# ---------- 4) Conectividade: union-find x BFS ----------
def exp_conectividade():
    res = []
    for V in (1000, 5000, 20000):
        for dens, fator in (("esparso", 0.5), ("denso", 4)):
            rnd = random.Random(V)
            L, T = ["E A"], ["E0"]
            for _ in range(V):
                L.append("R r"); T.append("R")
            pares = set()
            while len(pares) < int(fator * V):
                a, b = rnd.sample(range(V), 2); pares.add((min(a, b), max(a, b)))
            for a, b in pares:
                L.append(f"T {a} {b} 1"); T.append("T")
            for _ in range(2000):
                L.append(f"CC {rnd.randrange(V)} {rnd.randrange(V)}"); T.append("CC")
            for metodo, extra in (("union_find", ()), ("bfs", ("--bfs",))):
                rows, tempo = repete(L, T, extra)
                res.append([V, dens, len(pares), metodo, round(tempo["T"]), round(tempo["CC"]),
                            round(media(rows, T, "T", "passos_uf"), 3),
                            round(media(rows, T, "CC", "passos_uf"), 3),
                            round(media(rows, T, "CC", "visitadas_bfs"), 1)])
            print("conectividade", V, dens, flush=True)
    salva("conectividade.csv", ["V", "densidade", "rotas", "metodo", "ns_T", "ns_CC",
                                "passos_uf_por_T", "passos_uf_por_CC", "visitadas_por_CC"], res)


if __name__ == "__main__":
    qual = sys.argv[3] if len(sys.argv) > 3 else "todos"
    for nome, f in (("escala", exp_escala), ("rotatividade", exp_rotatividade),
                    ("perfis", exp_perfis), ("conectividade", exp_conectividade)):
        if qual in ("todos", nome):
            f()
