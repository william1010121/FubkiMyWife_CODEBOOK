from decimal import *; from fractions import Fraction
setcontext(Context(prec=MAX_PREC, Emax=MAX_EMAX,
  rounding=ROUND_FLOOR))
print(Decimal(input()) * Decimal(input()))
Fraction("3.14159").limit_denominator(10).numerator # 22
map(int, input().split()); pow(a, b, M) # a^b%M
arr = [list(map(int, input().split())) # N*M
  for _ in range(N)]
from random import *
randrange(L, R, step) # [L,R) L+k*step
randint(L, R) # int [L,R]
choice(seq); choices(seq, k=k) # 1 item / k items
shuffle(seq); uniform(L, R) # float [L,R]
print(f"num: {num}, pi: {pi:.2f}, str: {text}")
print(1, 2, 3, 4, sep=" | ", end=" <-- END\n")
a = open("in.txt").read() # read whole content
open("out.txt", "w").write("123\n")
import sys # IO redirection
sys.stdin=open("in.txt"); sys.stdout=open("out.txt","w")
print("123", file=sys.stderr)
dat = sys.stdin.buffer.read().split()
n = int(dat[0]); arr = list(map(int, dat[1:n+1]))
sys.set_int_max_str_digits(5000000)
