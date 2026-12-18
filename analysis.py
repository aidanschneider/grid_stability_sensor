

import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

# logged between 2:30pm-3:00pm EST (7:30pm-8:00pm UTC)
SENSOR_LOG = "firmware/screenlog.txt"
FNET_CSV = "FDR1667_Holyoke_MA_Frequency_20261106_1740_20261107_0940_UTC.csv"
START_UTC = "2026-11-06 19:30" 
MINUTES = 30
 
# isolating 30 minute time window
fnet = pd.read_csv(FNET_CSV, parse_dates=["Timestamp_UTC"])
start = pd.Timestamp(START_UTC)
fnet = fnet[(fnet.Timestamp_UTC >= start) & (fnet.Timestamp_UTC < start + pd.Timedelta(minutes=MINUTES))]
fnet_t = (fnet.Timestamp_UTC - start).dt.total_seconds().to_numpy()
fnet_f = fnet.FinalFreq_Hz.to_numpy()
 
# representing "no signal" as a gap
sensor_f = pd.to_numeric(pd.Series(open(SENSOR_LOG).read().splitlines()).str.replace("Hz", ""),
                         errors="coerce").to_numpy()
sensor_t = np.linspace(0, MINUTES * 60, len(sensor_f))


fig, (ax1, ax2, ax3) = plt.subplots(3, 1, figsize=(11, 12), height_ratios=[3, 3, 1.5])
 
# Frequency over time
ax1.plot(fnet_t / 60, fnet_f, label="FNET")
ax1.plot(sensor_t / 60, sensor_f, label="My sensor")
ax1.axhline(60, color="gray", ls="--")
ax1.set(xlabel=f"Minutes after {START_UTC} UTC", ylabel="Frequency (Hz)")
ax1.legend()

# probability distribution plot
bins = np.arange(59.950, 60.0505, 0.002)
for name, f in (("FNET", fnet_f), ("My sensor", sensor_f)):
    f = f[~np.isnan(f)]
    ax2.hist(f, bins=bins, density=True, alpha=0.5,
             label=f"{name}: mean {f.mean():.4f} Hz, std {f.std() * 1000:.1f} mHz")
ax2.axvline(60, color="gray", ls="--")
ax2.set(xlabel="Frequency (Hz)", ylabel="Probability density")
ax2.legend()

# confidence interval plot
for y, (name, f) in enumerate((("FNET", fnet_f), ("My sensor", sensor_f))):
    f = f[~np.isnan(f)]
    lo95, lo68, hi68, hi95 = np.percentile(f, [2.5, 16, 84, 97.5])
    ax3.plot([lo95, hi95], [y, y], color=f"C{y}", lw=2)
    ax3.plot([lo68, hi68], [y, y], color=f"C{y}", lw=8, alpha=0.6)
    ax3.plot(f.mean(), y, "o", color="black")
    print(f"{name}: 95% of readings between {lo95:.3f} and {hi95:.3f} Hz")
ax3.axvline(60, color="gray", ls="--")
ax3.set(yticks=[0, 1], yticklabels=["FNET", "My sensor"], ylim=(-0.6, 1.6),
        xlim=ax2.get_xlim(), xlabel="Frequency (Hz)  (thick = middle 68%, thin = middle 95%, dot = mean)")

plt.tight_layout()
plt.show()