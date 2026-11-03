COMP   = mpicxx
CFLAGS = -std=c++11 -O2 -fopenmp
LFLAGS = -fopenmp

BUILDDIR = build

.PHONY: all clean

all: $(BUILDDIR)/hello_jobstep $(BUILDDIR)/jobscript.pbs

$(BUILDDIR)/hello_jobstep: hello_jobstep.o | $(BUILDDIR)
	${COMP} ${LFLAGS} hello_jobstep.o -o $@

hello_jobstep.o: hello_jobstep.cpp
	${COMP} ${CFLAGS} -c hello_jobstep.cpp

$(BUILDDIR)/jobscript.pbs: jobscript.pbs | $(BUILDDIR)
	cp jobscript.pbs $@

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

clean:
	rm -rf $(BUILDDIR) *.o
