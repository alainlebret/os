# Builds every example: one make per chapter directory (2_shell holds only
# scripts). $(MAKE) passes the options on (-j, -k, variables), and a chapter
# that fails stops the build with its status, so that the CI sees it.
SUBDIRS = 1_process 3_files 4_memory 5_synchronization 6_interprocess 7_sockets 8_multiplexing 9_threads 10_various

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
