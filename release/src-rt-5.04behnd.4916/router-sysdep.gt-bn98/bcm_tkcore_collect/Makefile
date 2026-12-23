EXE := bcm_tkcore_collect

OBJS := dump_collect.o

LIBS := -L$(HND_SRC)/router/lzo-2.10/src/.libs -llzo2

CFLAGS += -Werror -Wfatal-errors -I$(HND_SRC)/router/lzo-2.10/include

default: install

all: $(EXE)

EXE_INSTALL_DIR       := $(BCM_FSBUILD_DIR)/bin

install: all
	mkdir -p $(EXE_INSTALL_DIR)
	install -p -m 755 $(EXE) $(EXE_INSTALL_DIR)
	mkdir -p $(INSTALLDIR)/bin
	install -p -m 755 $(EXE) $(INSTALLDIR)/bin

clean:
	rm -f *.o *.d $(EXE)
	rm -f $(EXE_INSTALL_DIR)/$(EXE)


$(EXE): $(OBJS)
	$(CC) $(BCM_LD_FLAGS) $(BCM_LIB_PATH) -o $@ $(OBJS) $(LIBS)


# Set VPATH because we want to compile in a seperate dir than source.
name := $(lastword $(MAKEFILE_LIST))
mdir := $(realpath $(dir $(name)))
VPATH=$(mdir)

# Generate and use dependencies.
CFLAGS += -MD
-include $(OBJS:%.o=%.d)
