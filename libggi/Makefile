CC = gcc
PGFLAGS = #-pg
WARNINGS = -Wall -Wpointer-arith -Wsign-compare -Wswitch -Wconversion -Wshadow -Wreturn-type -Wmissing-prototypes -Wstrict-prototypes
CFLAGS = -O2 $(WARNINGS) $(INCLUDES) $(PGFLAGS) -D_REENTRANT
LDFLAGS = $(LIBS) -lggi -lm $(PGFLAGS)

PROGRAMS = 3d alpha_ggis subdemo spinmodule.so dots giidemo rds mandel testpattern polar
all: $(PROGRAMS)

3d:	3d.o

alpha_ggis:	alpha_ggis.o

subdemo:	subdemo.o
	$(CC) -o subdemo subdemo.o $(LDFLAGS) -lpthread -lgg

spinmodule.so:	spinmodule.c
	gcc $(CFLAGS) -fPIC -shared -o spinmodule.so spinmodule.c


clean:
	rm -f *.o
	rm -f $(PROGRAMS)
