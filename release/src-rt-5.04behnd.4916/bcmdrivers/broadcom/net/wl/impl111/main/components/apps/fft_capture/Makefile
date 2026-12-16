BRANCH_DEP_INCS := -I$(BASEDIR)/components/wlioctl/include \
                   -I$(BASEDIR)/components/proto/include
#######################

#includes needed for ML/AI applications
ML_INCLUDES	:=	-I$(BCM_FSBUILD_DIR)/public/include \
			-I$(BCM_FSBUILD_DIR)/private/include \
			-I$(BCM_FSBUILD_DIR)/bcmdrivers/include

INCDIR		:=	-I$(TOP)/shared \
			-I$(SRCBASE)/include \
			-I$(SRCBASE)/shared/bcmwifi/include \
			-I$(BASEDIR)/components/wlioctl/include \
			-I$(BASEDIR)/components/proto/include

ifneq ($(BUILD_BCM_BSTORM),)
#INCDIR += $(ML_INCLUDES)
# Brainstorm libraries
CCFLAGS += -DFFT_ML_BUILD
CXXFLAGS += -DFFT_ML_BUILD
ML_LIBS := -L$(BCM_FSBUILD_DIR)/private/lib -L$(BCM_FSINSTALL_DIR)/lib
ML_LIBS += -lbstorm_external_delegate -Wl,--start-group -lbstorm_core -lbstorm_cpu -lbstorm_bstm -lbstorm_refsw -lbstorm_client -Wl,--end-group -lbstorm_external -lbstorm_flatbuf
# Tensorflow lite libraries
ML_LIBS += -ltensorflow-lite
CXXFLAGS += $(ML_INCLUDES)
$(info FFT Capture is BSTORM enabled)
#$(error BUILD_BCM_BSTORM=$(BUILD_BCM_BSTORM) INCDIR=$(INCDIR))
else
#$(error BUILD_BCM_BSTORM=$(BUILD_BCM_BSTORM))
endif

# WL scanning flags
CCFLAGS += -DBRCM_WL_IOCTL -DLINUX
CCFLAGS += -pthread $(INCDIR)
LDFLAGS =  -lpthread -lm
ROUTER_LDFLAGS = -L$(TOP)/shared -lshared -L$(TOP)/nvram -L$(INSTALLDIR)/nvram/usr/lib  -lnvram
LDFLAGS += $(ROUTER_LDFLAGS) -lgcc_s
LDFLAGS += $(USR_LDFLAGS)

ifneq ($(BUILD_BCM_BSTORM),)
CC_OBJS := fft_ml.o
LDFLAGS += $(ML_LIBS)
endif

C_OBJS := fft_capture.o kiss_fft.o
ALL_OBJS := $(C_OBJS) $(CC_OBJS)

APP = fft_capture

all: $(APP)

$(APP): $(C_OBJS) $(CC_OBJS)
	$(CXX) $(LDFLAGS) -o $@  $(C_OBJS) $(CC_OBJS)

$(C_OBJS): %.o: %.c
	@echo " "
	@echo "Making $<"
	$(CC) $(CCFLAGS) -c $<

$(CC_OBJS): %.o: %.cc
	@echo " "
	@echo "Making $<"
	$(CXX) $(CXXFLAGS) -c $<

install: $(APP)
	install -d $(INSTALLDIR)/usr/sbin
	install -m 755 $(APP) $(INSTALLDIR)/usr/sbin

#.PHONY: clean all install $(APP) $(ALL_OBJS)
clean:
	-rm -f *.o *~ *.a $(APP)
