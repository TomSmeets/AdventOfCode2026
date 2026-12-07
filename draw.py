import pandas as pd
import matplotlib.pyplot as plt
df  = pd.read_csv("plot2.csv")
df.plot(kind='scatter',x='x',y='y') # scatter plot
plt.show()
# df.plot(kind='hist')  # histogram
