AC_PREREQ([2.71])
AC_INIT([eternal-torment], [0.3], [smoooth.y62wj@passmail.net])
AC_CONFIG_SRCDIR([src/main.c])
AC_CONFIG_HEADERS([config.h])

dnl --- Initialize Automake ---
dnl 'foreign' tells automake not to require GNU files like NEWS/AUTHORS
dnl 'subdir-objects' is required since your source is inside src/
AM_INIT_AUTOMAKE([foreign subdir-objects])
AC_CANONICAL_HOST

dnl --- Checks for programs ---
AC_PROG_CC
AC_PROG_INSTALL
AC_PROG_MAKE_SET

dnl --- Native Assembly Support ---
AM_PROG_AS
AC_CHECK_PROG(HAVE_GDB, [gdb], [found], [not-found])
AC_CHECK_PROG(HAVE_LD, [ld], [found], [not-found])
AC_CHECK_PROG([HAVE_NASM], [nasm], [nasm])
AC_CHECK_PROG([HAVE_YASM], [yasm], [yasm])

is_aarch64=no
AS_CASE([$host_cpu],
  [aarch64*], [
    AC_MSG_NOTICE([Detected 64-bit ARM architecture (AArch64)])
    AC_DEFINE([IS_AARCH64], [1], [Building for 64-bit ARM])
    is_aarch64=yes
  ],
  [arm*], [
    AC_MSG_NOTICE([Detected 32-bit ARM architecture])
  ],
  [x86_64*|i?86*], [
    AC_MSG_NOTICE([Detected x86 architecture])
  ],
  [AC_MSG_WARN([Unrecognized architecture: $host_cpu])]
)
AM_CONDITIONAL([IS_AARCH64], [test "$is_aarch64" = "yes"])

dnl --- Checks for libraries ---
dnl Using actual functions to ensure libraries are detected correctly
AC_CHECK_LIB([m], [cos])
AC_CHECK_LIB([GL], [glBegin])
AC_CHECK_LIB([GLU], [gluNewQuadric])
AC_CHECK_LIB([X11], [XOpenDisplay])
AC_CHECK_LIB([glut], [glutInit])

dnl --- Checks for header files ---
AC_CHECK_HEADERS([unistd.h])

dnl --- Checks for library functions ---
AC_CHECK_FUNCS([memset])

dnl --- Generate Output Files ---
dnl IMPORTANT: 'Makefile' must be listed first to generate the root Makefile.
dnl All sub-paths now point to the 'src/' directory structure.
AC_CONFIG_FILES([
    Makefile
    src/ass/Makefile
    src/ass-intel-x86/Makefile
    src/cube1/Makefile
    src/freeglut/Makefile
    src/SpinningCube/Makefile
])

AC_OUTPUT

AC_MSG_NOTICE([
(⊃｡•‿•｡)⊃━⭑･ﾟﾟ･*:༅｡.｡༅: ﾟ: :✼✿ 
Configuration for $PACKAGE_NAME is ready.
☽༓･*˚⁺‧
])