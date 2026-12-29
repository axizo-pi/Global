#
# Basic stuff copied from V3DLib Makefile and sub-makefiles.
#
MAKEFLAGS += --no-print-directory

DEBUG=1

ifeq ($(DEBUG), 1)
$(info Using default DEBUG=1)
$(info To override, call make with `make (-e) `DEBUG=0`)
endif

#BASE=~/projects/Global
BASE=.

# Object directory
OBJDIR := ${BASE}/obj

CXX_FLAGS = \
 -Wall \
 -Wconversion \
 -Wno-psabi \
 -pthread

# Debug mode
ifeq ($(DEBUG), 1)
  CXX_FLAGS += -DDEBUG -g
  OBJDIR := $(OBJDIR)/debug
else
  # -DNDEBUG	disables assertions
  # -g0 still adds debug info, using -s instead
  CXX_FLAGS += -DNDEBUG -s -Wno-unused-variable -Wno-unused-but-set-variable
  OBJDIR := $(OBJDIR)/release
endif

OBJ := \
  src/Settings.o  \
  src/Timer.o  \
  src/debug.o  \
  src/gstring.o  \
  src/Log.o  \
  src/ghelpers.o  \
  src/basics.o

LIB = $(patsubst %,$(OBJDIR)/%,$(OBJ))
#$(info LIB:  $(LIB))

#
# Dependencies from list of object files
#
-include $(LIB:.o=.d)

#.PHONY: help clean all lib test $(EXAMPLES) init
.PHONY: all init clean
#
# Following prevents deletion of object files after linking.
# Otherwise, deletion happens for targets of the form '%.o'.
#
.PRECIOUS: $(OBJDIR)/%.o

LIB = $(patsubst %,$(OBJDIR)/%,$(OBJ))


CPP=g++ -std=c++17 -c -MMD -MP -MF"$(@:%.o=%.d)" -I $(BASE)/src $(CXX_FLAGS)
LINK=g++

#
# Rule for creating c++ object files
#
$(OBJDIR)/%.o: %.cpp | init
	@echo Compiling $<
	@mkdir -p $(@D)
	@$(CPP) -o $@ $< 


#############################################################

LIBGLOBAL=$(OBJDIR)/libGlobal.a


all: $(LIBGLOBAL)

init:
	@mkdir -p $(OBJDIR)/src

clean:
	@$(SUDO) rm -rf obj/*

$(LIBGLOBAL): $(LIB)
	@echo Creating $@
	@mkdir -p $(@D)
	@ar qcs $@ $(LIB)


#############################################################
# Targets for Unit tests
#############################################################
LIBS+= -L $(OBJDIR) -l Global

$(info CPP:  $(CPP))

$(OBJDIR)/test/%.o: Tests/%.cpp | init
	@echo Compiling $<
	@mkdir -p $(@D)
	@$(CPP) -o $@ $< 

TESTS_OBJ = \
 $(OBJDIR)/test/testMain.o \
 $(OBJDIR)/test/testLog.o
$(info TESTS_OBJ:  $(TESTS_OBJ))

init_test:
	@mkdir -p obj/test 

UNIT_TESTS := $(OBJDIR)/bin/runTests

$(UNIT_TESTS): $(TESTS_OBJ) $(LIBGLOBAL)
	@echo Linking unit tests
	@mkdir -p $(@D)
	$(LINK) $^ -o $@ $(LIBS)

runTests: $(UNIT_TESTS) init_test

make_test: runTests

test : make_test
	@echo Running unit tests with \'sudo $(UNIT_TESTS)\'
	@sudo $(UNIT_TESTS)

