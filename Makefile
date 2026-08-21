# -*- makefile-bsdmake -*-

VIER_V_MJ = 0
VIER_V_MI = 1
VIER_V_PA = 0

PROG = runvier

CXXFLAGS = -I./hh -std=c++26 \
	-Wall -Wextra -Wpedantic \
	-DVIER_MAJOR=$(VIER_V_MJ) \
	-DVIER_MINOR=$(VIER_V_MI) \
	-DVIER_PATCH=$(VIER_V_PA)

SRCS = cc/startup.cc \
	cc/version.cc \
	cc/constants.cc \
	cc/prelude.cc \
	cc/parser.cc \
	cc/builtins/add.cc \
	cc/builtins/sub.cc \
	cc/builtins/mul.cc \
	cc/builtins/div.cc \
	cc/builtins/lt.cc \
	cc/builtins/lte.cc \
	cc/builtins/gt.cc \
	cc/builtins/eq.cc \
	cc/builtins/list.cc \
	cc/builtins/nullp.cc \
	cc/builtins/cons.cc \
	cc/builtins/princ.cc \
	cc/builtins/gte.cc \
	cc/builtins/not.cc \
	cc/builtins/head.cc \
	cc/builtins/rest.cc \
	cc/builtins/quit.cc

NOMAN = 1

.if exists(overrides.mk)
.include "overrides.mk"
.endif
.include <bsd.prog.mk>
