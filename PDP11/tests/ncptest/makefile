#! /usr/bin/make
#
# Build NCP (IMP) test program for PDP-11
#
# This depends upon two utilities being in the current search path:
#    macro11:
#	https://github.com/j-hoppe/MACRO11
#    obj2bin:
#	https://github.com/AK6DN/obj2bin
#
MACRO11	=	macro11
OBJ2BIN	=	obj2bin
NCPTEST =	ncptest.bin

SRCS	=	low.mac callc.mac trap.mac consio.mac ticks.mac \
		lhdh11.mac impmsg.mac ncptest.mac

$(NCPTEST):	$(SRCS)
	$(MACRO11) -o $(basename $@).obj -l $(basename $@).lst $(SRCS)
	$(OBJ2BIN) --rt11 --binary --outfile=$@ $(basename $@).obj

clean:
	-rm -f $(NCPTEST) *.obj *.lst
