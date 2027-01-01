AUTOMAKE_OPTIONS = subdir-objects

AM_CPPFLAGS = \
	-I../include -I$(top_srcdir)/include \
	-I../common -I$(top_srcdir)/common \
	@LIBCERROR_CPPFLAGS@ \
	@LIBCTHREADS_CPPFLAGS@ \
	@LIBCDATA_CPPFLAGS@ \
	@LIBCLOCALE_CPPFLAGS@ \
	@LIBCNOTIFY_CPPFLAGS@ \
	@LIBCSPLIT_CPPFLAGS@ \
	@LIBUNA_CPPFLAGS@ \
	@LIBCFILE_CPPFLAGS@ \
	@LIBCPATH_CPPFLAGS@ \
	@LIBBFIO_CPPFLAGS@ \
	@LIBFVALUE_CPPFLAGS@ \
	@PTHREAD_CPPFLAGS@ \
	@LIBBFOVERLAY_DLL_IMPORT@

BUILT_SOURCES = package.m4

check_AUTOTESTS = \
	test_library \
	test_manpages \
	test_tools

check_PROGRAMS = \
	bfoverlay_test_cow_allocation_table_block \
	bfoverlay_test_cow_file \
	bfoverlay_test_cow_file_header \
	bfoverlay_test_descriptor_file \
	bfoverlay_test_error \
	bfoverlay_test_handle \
	bfoverlay_test_layer \
	bfoverlay_test_notify \
	bfoverlay_test_range \
	bfoverlay_test_support \
	bfoverlay_test_tools_bfoverlaymount \
	bfoverlay_test_tools_getopt \
	bfoverlay_test_tools_mount_file_entry \
	bfoverlay_test_tools_mount_file_system \
	bfoverlay_test_tools_mount_fuse \
	bfoverlay_test_tools_mount_handle \
	bfoverlay_test_tools_output \
	bfoverlay_test_tools_signal

bfoverlay_test_cow_allocation_table_block_SOURCES = \
	bfoverlay_test_cow_allocation_table_block.c \
	bfoverlay_test_functions.c bfoverlay_test_functions.h \
	bfoverlay_test_libbfio.h \
	bfoverlay_test_libcerror.h \
	bfoverlay_test_libbfoverlay.h \
	bfoverlay_test_macros.h \
	bfoverlay_test_memory.c bfoverlay_test_memory.h \
	bfoverlay_test_unused.h

bfoverlay_test_cow_allocation_table_block_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libbfoverlay/libbfoverlay.la \
	@LIBCERROR_LIBADD@

bfoverlay_test_cow_file_SOURCES = \
	bfoverlay_test_cow_file.c \
	bfoverlay_test_functions.c bfoverlay_test_functions.h \
	bfoverlay_test_libbfio.h \
	bfoverlay_test_libbfoverlay.h \
	bfoverlay_test_libcerror.h \
	bfoverlay_test_macros.h \
	bfoverlay_test_memory.c bfoverlay_test_memory.h \
	bfoverlay_test_unused.h

bfoverlay_test_cow_file_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libbfoverlay/libbfoverlay.la \
	@LIBCERROR_LIBADD@

bfoverlay_test_cow_file_header_SOURCES = \
	bfoverlay_test_cow_file_header.c \
	bfoverlay_test_functions.c bfoverlay_test_functions.h \
	bfoverlay_test_libbfio.h \
	bfoverlay_test_libcerror.h \
	bfoverlay_test_libbfoverlay.h \
	bfoverlay_test_macros.h \
	bfoverlay_test_memory.c bfoverlay_test_memory.h \
	bfoverlay_test_unused.h

bfoverlay_test_cow_file_header_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libbfoverlay/libbfoverlay.la \
	@LIBCERROR_LIBADD@

bfoverlay_test_descriptor_file_SOURCES = \
	bfoverlay_test_descriptor_file.c \
	bfoverlay_test_functions.c bfoverlay_test_functions.h \
	bfoverlay_test_libbfio.h \
	bfoverlay_test_libbfoverlay.h \
	bfoverlay_test_libcerror.h \
	bfoverlay_test_macros.h \
	bfoverlay_test_memory.c bfoverlay_test_memory.h \
	bfoverlay_test_unused.h

bfoverlay_test_descriptor_file_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libbfoverlay/libbfoverlay.la \
	@LIBCERROR_LIBADD@

bfoverlay_test_error_SOURCES = \
	bfoverlay_test_error.c \
	bfoverlay_test_libbfoverlay.h \
	bfoverlay_test_macros.h \
	bfoverlay_test_unused.h

bfoverlay_test_error_LDADD = \
	../libbfoverlay/libbfoverlay.la

bfoverlay_test_handle_SOURCES = \
	bfoverlay_test_function_hooks.c bfoverlay_test_function_hooks.h \
	bfoverlay_test_functions.c bfoverlay_test_functions.h \
	bfoverlay_test_getopt.c bfoverlay_test_getopt.h \
	bfoverlay_test_handle.c \
	bfoverlay_test_libbfio.h \
	bfoverlay_test_libbfoverlay.h \
	bfoverlay_test_libcerror.h \
	bfoverlay_test_libclocale.h \
	bfoverlay_test_libcnotify.h \
	bfoverlay_test_libuna.h \
	bfoverlay_test_macros.h \
	bfoverlay_test_memory.c bfoverlay_test_memory.h \
	bfoverlay_test_rwlock.c bfoverlay_test_rwlock.h \
	bfoverlay_test_unused.h

bfoverlay_test_handle_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libbfoverlay/libbfoverlay.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

bfoverlay_test_layer_SOURCES = \
	bfoverlay_test_layer.c \
	bfoverlay_test_libbfoverlay.h \
	bfoverlay_test_libcerror.h \
	bfoverlay_test_macros.h \
	bfoverlay_test_memory.c bfoverlay_test_memory.h \
	bfoverlay_test_unused.h

bfoverlay_test_layer_LDADD = \
	../libbfoverlay/libbfoverlay.la \
	@LIBCERROR_LIBADD@

bfoverlay_test_notify_SOURCES = \
	bfoverlay_test_function_hooks.c bfoverlay_test_function_hooks.h \
	bfoverlay_test_libbfoverlay.h \
	bfoverlay_test_libcerror.h \
	bfoverlay_test_macros.h \
	bfoverlay_test_notify.c \
	bfoverlay_test_unused.h

bfoverlay_test_notify_LDADD = \
	../libbfoverlay/libbfoverlay.la \
	@LIBCERROR_LIBADD@

bfoverlay_test_range_SOURCES = \
	bfoverlay_test_libbfoverlay.h \
	bfoverlay_test_libcdata.h \
	bfoverlay_test_libcerror.h \
	bfoverlay_test_macros.h \
	bfoverlay_test_memory.c bfoverlay_test_memory.h \
	bfoverlay_test_range.c \
	bfoverlay_test_unused.h

bfoverlay_test_range_LDADD = \
	../libbfoverlay/libbfoverlay.la \
	@LIBCERROR_LIBADD@

bfoverlay_test_support_SOURCES = \
	bfoverlay_test_libbfoverlay.h \
	bfoverlay_test_libcerror.h \
	bfoverlay_test_macros.h \
	bfoverlay_test_support.c \
	bfoverlay_test_unused.h

bfoverlay_test_support_LDADD = \
	../libbfoverlay/libbfoverlay.la \
	@LIBCERROR_LIBADD@

bfoverlay_test_tools_bfoverlaymount_SOURCES = \
	../bfoverlaytools/bfoverlaymount.c \
	../bfoverlaytools/bfoverlaytools_getopt.c ../bfoverlaytools/bfoverlaytools_getopt.h \
	../bfoverlaytools/bfoverlaytools_output.c ../bfoverlaytools/bfoverlaytools_output.h \
	../bfoverlaytools/bfoverlaytools_signal.c ../bfoverlaytools/bfoverlaytools_signal.h \
	../bfoverlaytools/mount_dokan.c ../bfoverlaytools/mount_dokan.h \
	../bfoverlaytools/mount_file_entry.c ../bfoverlaytools/mount_file_entry.h \
	../bfoverlaytools/mount_file_system.c ../bfoverlaytools/mount_file_system.h \
	../bfoverlaytools/mount_fuse.c ../bfoverlaytools/mount_fuse.h \
	../bfoverlaytools/mount_handle.c ../bfoverlaytools/mount_handle.h \
	bfoverlay_test_function_hooks.c bfoverlay_test_function_hooks.h \
	bfoverlay_test_libbfoverlay.h \
	bfoverlay_test_libcerror.h \
	bfoverlay_test_macros.h \
	bfoverlay_test_memory.c bfoverlay_test_memory.h \
	bfoverlay_test_tools_bfoverlaymount.c \
	bfoverlay_test_unused.h

bfoverlay_test_tools_bfoverlaymount_CPPFLAGS = \
	$(AM_CPPFLAGS) \
	@LIBFUSE_CPPFLAGS@ \
	-Dmain=bfoverlaymount_main \
	-Dwmain=bfoverlaymount_main

bfoverlay_test_tools_bfoverlaymount_LDADD = \
	@LIBFUSE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libbfoverlay/libbfoverlay.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@LIBINTL@ \
	@PTHREAD_LIBADD@

bfoverlay_test_tools_getopt_SOURCES = \
	../bfoverlaytools/bfoverlaytools_getopt.c ../bfoverlaytools/bfoverlaytools_getopt.h \
	bfoverlay_test_macros.h \
	bfoverlay_test_tools_getopt.c \
	bfoverlay_test_unused.h

bfoverlay_test_tools_getopt_LDADD = \
	@LIBCNOTIFY_LIBADD@ \
	../libbfoverlay/libbfoverlay.la \
	@LIBCERROR_LIBADD@

bfoverlay_test_tools_mount_file_entry_SOURCES = \
	../bfoverlaytools/mount_file_entry.c ../bfoverlaytools/mount_file_entry.h \
	../bfoverlaytools/mount_file_system.c ../bfoverlaytools/mount_file_system.h \
	bfoverlay_test_libbfoverlay.h \
	bfoverlay_test_libcerror.h \
	bfoverlay_test_macros.h \
	bfoverlay_test_memory.c bfoverlay_test_memory.h \
	bfoverlay_test_tools_mount_file_entry.c \
	bfoverlay_test_unused.h

bfoverlay_test_tools_mount_file_entry_LDADD = \
	@LIBCDATA_LIBADD@ \
	../libbfoverlay/libbfoverlay.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

bfoverlay_test_tools_mount_file_system_SOURCES = \
	../bfoverlaytools/mount_file_system.c ../bfoverlaytools/mount_file_system.h \
	bfoverlay_test_function_hooks.c bfoverlay_test_function_hooks.h \
	bfoverlay_test_libbfoverlay.h \
	bfoverlay_test_libcerror.h \
	bfoverlay_test_macros.h \
	bfoverlay_test_memory.c bfoverlay_test_memory.h \
	bfoverlay_test_tools_mount_file_system.c \
	bfoverlay_test_unused.h

bfoverlay_test_tools_mount_file_system_LDADD = \
	@LIBCDATA_LIBADD@ \
	../libbfoverlay/libbfoverlay.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

bfoverlay_test_tools_mount_fuse_SOURCES = \
	../bfoverlaytools/mount_file_entry.c ../bfoverlaytools/mount_file_entry.h \
	../bfoverlaytools/mount_file_system.c ../bfoverlaytools/mount_file_system.h \
	../bfoverlaytools/mount_fuse.c ../bfoverlaytools/mount_fuse.h \
	../bfoverlaytools/mount_handle.c ../bfoverlaytools/mount_handle.h \
	bfoverlay_test_function_hooks.c bfoverlay_test_function_hooks.h \
	bfoverlay_test_libbfoverlay.h \
	bfoverlay_test_libcerror.h \
	bfoverlay_test_macros.h \
	bfoverlay_test_memory.c bfoverlay_test_memory.h \
	bfoverlay_test_tools_mount_fuse.c \
	bfoverlay_test_unused.h

bfoverlay_test_tools_mount_fuse_CPPFLAGS = \
	$(AM_CPPFLAGS) \
	@LIBFUSE_CPPFLAGS@

bfoverlay_test_tools_mount_fuse_LDADD = \
	@LIBFUSE_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libbfoverlay/libbfoverlay.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

bfoverlay_test_tools_mount_handle_SOURCES = \
	../bfoverlaytools/mount_file_entry.c ../bfoverlaytools/mount_file_entry.h \
	../bfoverlaytools/mount_file_system.c ../bfoverlaytools/mount_file_system.h \
	../bfoverlaytools/mount_handle.c ../bfoverlaytools/mount_handle.h \
	bfoverlay_test_function_hooks.c bfoverlay_test_function_hooks.h \
	bfoverlay_test_libbfoverlay.h \
	bfoverlay_test_libcerror.h \
	bfoverlay_test_macros.h \
	bfoverlay_test_memory.c bfoverlay_test_memory.h \
	bfoverlay_test_rwlock.c bfoverlay_test_rwlock.h \
	bfoverlay_test_tools_mount_handle.c \
	bfoverlay_test_unused.h

bfoverlay_test_tools_mount_handle_LDADD = \
	@LIBCDATA_LIBADD@ \
	../libbfoverlay/libbfoverlay.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

bfoverlay_test_tools_output_SOURCES = \
	../bfoverlaytools/bfoverlaytools_output.c ../bfoverlaytools/bfoverlaytools_output.h \
	bfoverlay_test_function_hooks.c bfoverlay_test_function_hooks.h \
	bfoverlay_test_libcerror.h \
	bfoverlay_test_macros.h \
	bfoverlay_test_tools_output.c \
	bfoverlay_test_unused.h

bfoverlay_test_tools_output_LDADD = \
	../libbfoverlay/libbfoverlay.la \
	@LIBCERROR_LIBADD@ \
	@LIBINTL@

bfoverlay_test_tools_signal_SOURCES = \
	../bfoverlaytools/bfoverlaytools_signal.c ../bfoverlaytools/bfoverlaytools_signal.h \
	bfoverlay_test_function_hooks.c bfoverlay_test_function_hooks.h \
	bfoverlay_test_libcerror.h \
	bfoverlay_test_macros.h \
	bfoverlay_test_tools_signal.c \
	bfoverlay_test_unused.h

bfoverlay_test_tools_signal_LDADD = \
	../libbfoverlay/libbfoverlay.la \
	@LIBCERROR_LIBADD@

AUTOM4TE = autom4te
AUTOTEST = $(AUTOM4TE) --language=autotest

SUFFIXES = .at

.at:
	$(AM_V_GEN)rm -f $@ $@.tmp; \
	$(AUTOTEST) -I '$(srcdir)' -o $@.tmp $< && \
	mv $@.tmp $@

atconfig: $(top_builddir)/config.status
	cd $(top_builddir) && $(SHELL) ./config.status tests/$@

check-build: $(check_PROGRAMS)

check-local: $(check_AUTOTESTS)
	@fail=0; \
	for test_suite in $(check_AUTOTESTS); do \
		$(AM_TESTS_ENVIRONMENT) $(SHELL) "./$$test_suite" $(TESTSUITEFLAGS) || fail=1; \
		echo ""; \
	done; \
	exit $$fail

clean-local:
	for test_suite in $(check_AUTOTESTS); do \
		test ! -f "$$test_suite" || $(SHELL) "./$$test_suite" --clean; \
	done

package.m4: $(top_srcdir)/configure.ac
	$(AM_V_GEN):; \
	{ \
	  echo 'm4_define([AT_PACKAGE_NAME], [$(PACKAGE_NAME)])' ; \
	  echo 'm4_define([AT_PACKAGE_TARNAME], [$(PACKAGE_TARNAME)])' ; \
	  echo 'm4_define([AT_PACKAGE_VERSION], [$(PACKAGE_VERSION)])' ; \
	  echo 'm4_define([AT_PACKAGE_STRING], [$(PACKAGE_STRING)])' ; \
	  echo 'm4_define([AT_PACKAGE_BUGREPORT], [$(PACKAGE_BUGREPORT)])' ; \
	} > $@

test_inputs_libbfoverlay.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) libbfoverlay

test_library: \
	package.m4 \
	test_inputs_libbfoverlay.at \
	test_library.at \
	test_macros.at

test_manpages: \
	package.m4 \
	test_manpages.at

test_tools: \
	package.m4 \
	test_macros.at \
	test_tools.at

EXTRA_DIST = \
	generate_test_inputs.sh \
	package.m4 \
	test_library.at \
	test_macros.at \
	test_manpages.at \
	test_tools.at

CLEANFILES = \
	$(check_AUTOTESTS) \
	*.exe \
	*.tmp \
	notify_stream.log \
	test_inputs_*.at

DISTCLEANFILES = \
	*.log \
	atconfig \
	Makefile \
	Makefile.in

