# Le os CSVs de resultados e gera as figuras do relatorio.
# Uso: python3 graficos.py <pasta resultados> <pasta graficos>
import csv, os, sys
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

RES, GRA = sys.argv[1], sys.argv[2]
os.makedirs(GRA, exist_ok=True)
plt.rcParams.update({"font.size": 8, "axes.titlesize": 8, "legend.fontsize": 7,
                     "axes.grid": True, "grid.alpha": 0.3, "pdf.fonttype": 42})
COR = {"A": "#1f77b4", "H": "#d62728"}
NOME = {"A": "AVL (A)", "H": "Hash (H)"}


def le(nome):
    with open(os.path.join(RES, nome)) as f:
        return list(csv.DictReader(f))


def salva(fig, nome):
    fig.tight_layout()
    fig.savefig(os.path.join(GRA, nome + ".pdf"))
    fig.savefig(os.path.join(GRA, nome + ".png"), dpi=200)
    plt.close(fig)


# Figura 1: tempo medio por operacao x N
esc = le("escala.csv")
ops = [("C", "Inserção (C)", 1), ("D", "Remoção (D)", 1), ("BP", "Busca exata (BP)", 1),
       ("BF_estreita", "BF estreita (largura 100)", 1), ("BF_larga", "BF larga (largura $10^5$)", 1e3),
       ("migracao", "Migração (E)", 1e6)]
fig, axs = plt.subplots(2, 3, figsize=(7, 3.9))
for ax, (op, tit, div) in zip(axs.flat, ops):
    for m in "AH":
        pts = [(int(r["N"]) / 1000, float(r["tempo_ns"]) / div) for r in esc if r["modo"] == m and r["op"] == op]
        rot = NOME[m]
        if op == "migracao":
            rot = "A para H" if m == "A" else "H para A"
        ax.plot([p[0] for p in pts], [p[1] for p in pts], "o-", color=COR[m], label=rot, ms=3)
    ax.set_title(tit)
    ax.set_xlabel("clientes cadastrados (mil)")
    ax.set_ylabel({1: "ns por comando", 1e3: "µs por comando", 1e6: "ms por migração"}[div])
    ax.set_ylim(bottom=0)
    if op == "BF_larga":
        ax.legend(loc="upper left", fontsize=6, handlelength=1.2)
    else:
        ax.legend(loc="best")
salva(fig, "escala")

# Figura 2: perfis de carga
per = le("perfis.csv")
fig, ax = plt.subplots(figsize=(3.3, 2.1))
perfis = ["atualizacoes", "consultas"]
for i, m in enumerate("AH"):
    vals = [float(next(r for r in per if r["perfil"] == p and r["modo"] == m)["total_ms"]) for p in perfis]
    xs = [j + (i - 0.5) * 0.36 for j in range(2)]
    b = ax.bar(xs, vals, 0.36, color=COR[m], label=NOME[m])
    ax.bar_label(b, fmt="%.0f", fontsize=7)
ax.set_xticks(range(2))
ax.set_xticklabels(["80% atualizações", "80% consultas"])
ax.set_ylabel("tempo total (ms)")
ax.legend()
salva(fig, "perfis")

# Figura 3: CC por union-find x BFS
con = le("conectividade.csv")
fig, ax = plt.subplots(figsize=(3.3, 2.3))
estilo = {("union_find", "esparso"): ("o-", "#2ca02c"), ("union_find", "denso"): ("s-", "#2ca02c"),
          ("bfs", "esparso"): ("o--", "#9467bd"), ("bfs", "denso"): ("s--", "#9467bd")}
for (met, den), (st, cor) in estilo.items():
    pts = [(int(r["V"]), float(r["ns_CC"]) / 1e3) for r in con if r["metodo"] == met and r["densidade"] == den]
    rot = ("union-find" if met == "union_find" else "BFS") + (", E = V/2" if den == "esparso" else ", E = 4V")
    ax.plot([p[0] for p in pts], [p[1] for p in pts], st, color=cor, label=rot, ms=3)
ax.set_xscale("log")
ax.set_yscale("log")
ax.set_xlabel("regiões (V)")
ax.set_ylabel("µs por consulta CC")
ax.legend()
salva(fig, "conectividade")
print("ok")
