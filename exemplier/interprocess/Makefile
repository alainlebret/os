SUBDIRS = pipes posix_messages shared_memory signal sockets timers unix_messages

all:
	for dir in $(SUBDIRS) ; do \
	$(MAKE) -C $$dir || exit 1 ; \
	done

clean:
	for dir in $(SUBDIRS) ; do \
	$(MAKE) -C $$dir clean || exit 1 ; \
	done

distclean:
	for dir in $(SUBDIRS) ; do \
	$(MAKE) -C $$dir distclean || exit 1 ; \
	done

.PHONY: distclean clean all
