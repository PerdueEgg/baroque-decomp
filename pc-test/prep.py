"""prep.py unit: the unit's source for a PC compiler: without the functions in MIPS assembly (host.c has them) and with one CodeWarrior habit written out"""
import re,sys
s=open('../src/%s.c'%sys.argv[1]).read()
s=re.sub(r'^asm (\w[^\n{]*\)) \{\n.*?^\}\n',r'\1;\n',s,flags=re.S|re.M)
s=re.sub(r'\*\(\(u8 \*\)to\)\+\+ = \*\(\(u8 \*\)from\)\+\+;','*(*(u8 **)&to)++ = *(*(u8 **)&from)++;',s)
sys.stdout.write('#line 1 "%s.c"\n'%sys.argv[1]+s)
