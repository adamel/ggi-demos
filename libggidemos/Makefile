
PGFLAGS=#-pg
CFLAGS=-Wall -O2 -pedantic $(PGFLAGS) -D_REENTRANT
LDFLAGS=-lggi -lm $(PGFLAGS)

all:	3d alpha_ggis subdemo spinmodule.so dots

3d:	3d.o

alpha_ggis:	alpha_ggis.o

subdemo:	subdemo.o
	$(CC) -o subdemo subdemo.o $(LDFLAGS) -lpthread 

spinmodule.so:	spinmodule.c
	gcc -rdynamic -fPIC -shared -Wl,-export-dynamic -o spinmodule.so spinmodule.c

