
board ?= ze6350
BOARD_DEF=BOARD_ZE6350
ifeq ($(board),ze6350)
CC=arm-zec-linux-gnueabi-gcc
CXX=arm-zec-linux-gnueabi-g++
CXXFLAGS=-std=c++11 -Wall -W
AR=arm-zec-linux-gnueabi-ar
RANLIB=arm-zec-linux-gnueabi-ranlib
OBJCOPY=arm-zec-linux-gnueabi-objcopy
STRIP=arm-zec-linux-gnueabi-strip
PKG_CONFIG ?= /home/${USER}/bin/arm-zec-pkg-config
BOARD_DEF=BOARD_ZE6350
SYSROOT=/home/${USER}/sysroot
endif

ifeq ($(board),clt2300)
CC=arm-clt2300-linux-gnueabihf-gcc
CXX=arm-clt2300-linux-gnueabihf-g++
CXXFLAGS=-std=c++11 -Wall -W
AR=arm-clt2300-linux-gnueabihf-ar
RANLIB=arm-clt2300-linux-gnueabihf-ranlib
OBJCOPY=arm-clt2300-linux-gnueabihf-objcopy
STRIP=arm-clt2300-linux-gnueabihf-strip
PKG_CONFIG ?= /home/${USER}/bin/arm-clt2300-pkg-config
BOARD_DEF=BOARD_CLT2300
SYSROOT=/home/${USER}/sysroot_clt2300
endif

ifeq ($(debug),1)
CFLAGS += -g -O0 -Wall -W -fPIC
#CFLAGS += -fprofile-arcs -ftest-coverage -DDMALLOC -I/home/yhkim/sysroot/usr/include
#LIBS += -ldmallocth -lgcov -lpthread -lanl
#CFLAGS += -I/home/${USER}/sysroot/usr/include
LDFLAGS += -L${SYSROOT}/usr/lib
else
CFLAGS += -g -Os -Wall -W -fPIC
endif

CFLAGS += -D$(BOARD_DEF) -DUSE_SPAWN

DESTDIR ?= ${SYSROOT}

prefix ?= /usr
libdir ?= $(prefix)/lib
pkgconfigdir ?= $(prefix)/lib/pkgconfig
includedir ?= $(prefix)/include

LIBFILENAME=libpaytermdrv.so
LIBSONAME=libpaytermdrv.so
SOLIBNAME=libpaytermdrv.so
STATIC_LIBFILENAME=libpaytermdrv.a


SRCDIRS = src include

CPPFLAGS += $(INCLUDES)

INCLUDES := $(foreach dir,$(SRCDIRS),-I$(dir))
SRCS     = $(foreach dir,$(SRCDIRS),$(wildcard $(dir)/*.c))

OBJS  	 := $(SRCS:%.c=%.o)
DEPDIR_STAMP = .depdir_stmp

all: $(STATIC_LIBFILENAME) $(LIBFILENAME)

$(LIBFILENAME): $(DEPDIR_STAMP) $(OBJS)
	$(CC) -shared -fPIC -Wl,-soname,$(LIBSONAME) -o $(LIBFILENAME) $(OBJS)
ifeq ($(debug),1)
	@$(OBJCOPY) --only-keep-debug $(LIBFILENAME) $(LIBFILENAME).debug
	@$(STRIP) --strip-debug --strip-unneeded $(LIBFILENAME) 
	@$(OBJCOPY) --add-gnu-debuglink $(LIBFILENAME).debug $(LIBFILENAME)
else
	@$(STRIP) --strip-debug --strip-unneeded $(LIBFILENAME)
endif

$(STATIC_LIBFILENAME): $(DEPDIR_STAMP) $(OBJS) 
	$(AR) -r $@ $(OBJS)
	$(RANLIB) $@

clean:
	rm -f $(STATIC_LIBFILENAME) $(LIBFILENAME) $(OBJS) $(LIBFILENAME).debug
	rm -rf $(DEPDIR) $(DEPDIR_STAMP)
ifeq ($(debug),1)
	rm -f $(SRCS:%.c=%.gcno)
	rm -f $(SRCS:%.c=%.gcda)
	rm -f $(SRCS:%.c=%.gcov)
	rm -f $(LIBFILENAME).debug
endif

sdk: clean
	tmp=`mktemp -d`; chmod 755 $$tmp; \
	make install DESTDIR=$$tmp && \
	(target_d=$$PWD; cd $$tmp && tar zcf $$target_d/libpaytermdrv-$(board)-dev.tgz .); \
	rm -rf $$tmp

install: all install-headers install-pc
	install -m644 $(LIBFILENAME) -D $(DESTDIR)$(libdir)/$(LIBFILENAME)
ifeq ($(install_static),1)
	install -m644 $(STATIC_LIBFILENAME) -D $(DESTDIR)/$(libdir)/$(STATIC_LIBFILENAME)
endif

install-headers:
	@cd include && \
	for f in payterm/drv/*.h; do \
		echo install -m644 $$f -D $(DESTDIR)$(includedir)/$$f; \
		install -m644 $$f -D $(DESTDIR)$(includedir)/$$f; \
	done

install-pc: libpaytermdrv.pc
	@f=$$(basename $<) ; \
	echo install -m644 $< -D $(DESTDIR)$(pkgconfigdir)/$$f; \
	install -m644 $< -D $(DESTDIR)$(pkgconfigdir)/$$f;

.PHONY:doc
doc:
	(cd doc&& doxygen driverapi.doxyfile)
	
#--------------------------------------------------------------------------

DEPDIR = .d
DEPFLAGS = -MT $@ -MMD -MP -MF $(DEPDIR)/$*.Td
COMPILE.c = $(CC) $(DEPFLAGS) $(CFLAGS) $(CPPFLAGS) $(TARGET_ARCH) -c
COMPILE.cc = $(CXX) $(DEPFLAGS) $(CXXFLAGS) $(CPPFLAGS) $(TARGET_ARCH) -c
POSTCOMPILE = @mv -f $(DEPDIR)/$*.Td $(DEPDIR)/$*.d && touch $@

$(DEPDIR_STAMP):
	@for d in $(SRCDIRS); \
		do \
			mkdir -p $(DEPDIR)/$$d; \
		done
	@touch $(DEPDIR_STAMP)
	
%.o : %.c
	$(COMPILE.c) $(OUTPUT_OPTION) $<
	$(POSTCOMPILE)

$(DEPDIR)/%.d: ;
.PRECIOUS: $(DEPDIR)/%.d
include $(wildcard $(patsubst %,$(DEPDIR)/%.d,$(basename $(SRCS))))
