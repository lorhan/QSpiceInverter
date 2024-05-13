#%%

import matplotlib.pyplot as plt

%matplotlib qt

with open("xin_raw.txt","r") as f:
    li_floats = [float(n) for n in f.read().replace(" ","").split(",")[0:-1]]



plt.plot(li_floats)
plt.show()
#%%

li_str = ['{0:.6f}'.format(n) for n in li_floats] 

xin = f"float xin[] = {{ {','.join(li_str)} }};"

print(xin)

#%%


with open("xin.h","w") as f:
    f.write(xin)
