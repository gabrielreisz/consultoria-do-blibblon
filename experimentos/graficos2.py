# Figuras dos experimentos complementares.
# Uso: python3 graficos2.py <pasta resultados> <pasta graficos>
import csv, math, os, sys
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

RES, GRA = sys.argv[1], sys.argv[2]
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


# altura da AVL x limites teoricos
alt = le("altura.csv")
fig, ax = plt.subplots(figsize=(3.3, 2.3))
for ch, st in (("muitas", "-"), ("poucas", "--")):
    pts = [(int(r["n"]), int(r["altura"])) for r in alt if r["chaves"] == ch]
    ax.plot([p[0] / 1000 for p in pts], [p[1] for p in pts], st, color="#1f77b4",
            label=f"altura medida ({ch} chaves)")
ns = [n for n in range(1000, 200001, 1000)]
ax.plot([n / 1000 for n in ns], [math.log2(n + 1) for n in ns], ":", color="gray", label=r"$\log_2(n+1)$ (árvore cheia)")
ax.plot([n / 1000 for n in ns], [1.44 * math.log2(n + 2) - 0.328 for n in ns], "-.", color="black",
        label=r"$1{,}44\log_2(n+2)-0{,}328$")
ax.set_xlabel("clientes inseridos (mil)")
ax.set_ylabel("altura")
ax.set_ylim(8, 27)
ax.legend(loc="lower right")
salva(fig, "altura")

# largura da faixa
lar = le("largura.csv")
fig, axs = plt.subplots(1, 2, figsize=(7, 2.3))
for m in "AH":
    pts = [(int(r["largura"]), float(r["tempo_ns"]) / 1000, float(r["comparacoes"])) for r in lar if r["modo"] == m]
    axs[0].plot([p[0] for p in pts], [p[1] for p in pts], "o-", color=COR[m], label=NOME[m], ms=3)
    axs[1].plot([p[0] for p in pts], [p[2] for p in pts], "o-", color=COR[m], label=NOME[m], ms=3)
G = int(lar[0]["G"])
for ax, yl in zip(axs, ("µs por BF", "comparações por BF")):
    ax.set_xscale("log"); ax.set_yscale("log")
    ax.axvline(G, color="gray", ls=":", lw=1)
    ax.text(G * 1.1, ax.get_ylim()[0] * 3, "largura = G", fontsize=6, color="gray")
    ax.set_xlabel("largura da faixa ($b-a$)")
    ax.set_ylabel(yl)
    ax.legend(loc="upper left")
salva(fig, "largura")

# poderes distintos
ch = le("chaves.csv")
fig, axs = plt.subplots(1, 3, figsize=(7, 2.2))
for ax, (campo, tit, div) in zip(axs, (("ns_C", "Inserção (C)", 1), ("ns_D", "Remoção (D)", 1), ("ns_BP", "BP (µs, escala log)", 1000))):
    for m in "AH":
        pts = [(int(r["G"]), float(r[campo]) / div) for r in ch if r["modo"] == m]
        ax.plot([p[0] for p in pts], [p[1] for p in pts], "o-", color=COR[m], label=NOME[m], ms=3)
    ax.set_xscale("log")
    if campo == "ns_BP":
        ax.set_yscale("log"); ax.set_ylabel("µs por comando")
    else:
        ax.set_ylim(bottom=0); ax.set_ylabel("ns por comando")
    ax.set_title(tit)
    ax.set_xlabel("poderes distintos (G)")
    ax.legend(loc="best")
salva(fig, "chaves")

# memoria e colisoes (dados do experimento de escala)
esc = [r for r in le("escala.csv") if r["op"] == "C"]
fig, axs = plt.subplots(1, 2, figsize=(7, 2.2))
for m in "AH":
    pts = [(int(r["N"]) / 1000, int(r["bytes_indice"]) / 2**20) for r in esc if r["modo"] == m]
    axs[0].plot([p[0] for p in pts], [p[1] for p in pts], "o-", color=COR[m], label=NOME[m], ms=3)
axs[0].set_xlabel("clientes (mil)"); axs[0].set_ylabel("memória do índice (MiB)"); axs[0].legend()
h = [r for r in esc if r["modo"] == "H"]
xs = [int(r["N"]) / 1000 for r in h]
axs[1].bar([x - 6 for x in xs], [int(r["colisoes_total"]) / 1000 for r in h], 12, color="#d62728", label="colisões (mil)")
axs[1].set_xlabel("clientes (mil)"); axs[1].set_ylabel("colisões (mil)")
ax2 = axs[1].twinx()
ax2.plot(xs, [int(r["grupos"]) / int(r["baldes"]) for r in h], "ks--", ms=3, label="fator de carga final")
ax2.set_ylim(0, 1); ax2.set_ylabel("grupos / baldes"); ax2.grid(False)
l1, n1 = axs[1].get_legend_handles_labels(); l2, n2 = ax2.get_legend_handles_labels()
axs[1].legend(l1 + l2, n1 + n2, loc="upper left")
salva(fig, "memoria")

# rotatividade
rot = le("rotatividade.csv")
fig, ax = plt.subplots(figsize=(3.3, 2.3))
grupos = [("muitas", "so_entra", "C"), ("muitas", "entra_e_sai", "C"), ("muitas", "entra_e_sai", "D"),
          ("poucas", "so_entra", "C"), ("poucas", "entra_e_sai", "C"), ("poucas", "entra_e_sai", "D")]
rot_lbl = ["M/só\nC", "M/e-s\nC", "M/e-s\nD", "P/só\nC", "P/e-s\nC", "P/e-s\nD"]
for i, m in enumerate("AH"):
    vals = [float(next(r for r in rot if (r["chaves"], r["carga"], r["op"], r["modo"]) == (g[0], g[1], g[2], m))["tempo_ns"]) for g in grupos]
    ax.bar([j + (i - 0.5) * 0.38 for j in range(len(grupos))], vals, 0.38, color=COR[m], label=NOME[m])
ax.set_xticks(range(len(grupos))); ax.set_xticklabels(rot_lbl, fontsize=6)
ax.set_ylabel("ns por comando"); ax.legend()
salva(fig, "rotatividade")

# fila
fi = le("fila.csv")
fig, ax = plt.subplots(figsize=(3.3, 2.1))
xs = [int(r["tamanho_fila"]) for r in fi]
ax.plot(xs, [float(r["ns_por_F"]) for r in fi], "o-", color="#ff7f0e", label="F (inserção)", ms=3)
ax.plot(xs, [float(r["ns_por_atendimento"]) for r in fi], "s-", color="#8c564b", label="Z (por atendimento)", ms=3)
ax.set_xscale("log"); ax.set_ylim(bottom=0)
ax.set_xlabel("clientes na fila ($f$)"); ax.set_ylabel("ns por operação"); ax.legend()
salva(fig, "fila")
print("ok")
