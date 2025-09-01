import matplotlib.pyplot as plt
import numpy as np
from statsmodels.nonparametric.kde import KDEUnivariate

plt.style.use('_mpl-gallery')
fig, ax = plt.subplots()

samples = np.loadtxt("r_distri")

grid = np.linspace(-5, 10, 500)

kde = KDEUnivariate(samples)
kde.fit(bw=0.1)                   # automatic bandwidth selection
pdf = kde.evaluate(grid)

# pdf = -np.log(pdf) / grid

ax.hist(samples, range=(grid[0], grid[-1]), density=True, bins=1000, linewidth=0.01, label = "hist")
ax.plot(grid, pdf, label = "pdf")
ax.legend()
ax.set(xlim=(0, 5), ylim=(0, 3))

plt.show()