
LIB = libbcmcrypto.so

all:
	@cp -f prebuilt/$(LIB) .

install: all
	install -d $(INSTALLDIR)/usr/lib
	install -m 755 libbcmcrypto.so $(INSTALLDIR)/usr/lib
	$(STRIP) $(INSTALLDIR)/usr/lib/libbcmcrypto.so

clean:
	rm -f *.o *.so *.a

dynamic: all install

include $(BUILD_DIR)/make.common
