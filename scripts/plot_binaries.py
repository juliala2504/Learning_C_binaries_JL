
# part 3: apparent vs. true masses. reads the fiiles from the output folder and plots:
# left: total mass vs. apparent mass, right: difference m_tot - m_obs vs. gesamtmasse
import numpy as np
import matplotlib.pyplot as plt

fig, (left, right) = plt.subplots(1, 2, figsize=(11, 4.5))

for name in ["SC100Myr", "SC200Myr", "SC300Myr"]:
    data = np.loadtxt(f"output/{name}_out.dat", comments="#")
    binary = data[:, 1] > 0            # column m2 > 0 = binary system
    total = data[binary, 2]
    obs = data[binary, 3]
    diff = data[binary, 4]

    left.scatter(total, obs, s=6, label=name)
    right.scatter(total, diff, s=6, label=name)

left.plot([0, 2], [0, 2], "k--")      # diagonal: no difference
left.set_xlabel("Total mass [solar masses]")
left.set_ylabel("Apparent mass [solar masses]")
left.legend()

right.set_xlabel("Total mass [solar masses]")
right.set_ylabel("Mass difference [solar masses]")
right.legend()

plt.savefig("output/plot.png", dpi=150)