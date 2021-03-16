# configure.ac - configure script configurations
#
# This file is a part of Grace.
# Copyright (C) 2021 Akib Azmain Turja
#
# Grace is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# Grace is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <http://www.gnu.org/licenses/>.

AC_PREREQ(2.59)
AC_INIT([grace], [0.0.2])

AC_CANONICAL_SYSTEM

# Check the architecture and configure accordingly
AC_MSG_CHECKING([host architecture])
arch="$(echo "$host" | sed 's/-/ /' | awk '{print $1}')"
AC_MSG_RESULT([${arch}])

supported_arches=$(
cat << "EOF"
    i386
    i486
    i586
    i686
EOF
)

AC_MSG_CHECKING([whether the architecture is supported])
if ! grep -q "$arch" <<< "${supported_arches}"
then
    AC_MSG_RESULT([no])
    AC_MSG_ERROR([

--------------------------------------------------------------------------------
Sorry, Grace doesn't support '${arch}' architecture right now.

Currently supported architectures are:

${supported_arches}

Grace is now under heavy development, so many architectures are not supported.
Support for those architectures may be added in future. You can wait for Grace
to support your architecture or help to port Grace to your architecture.
--------------------------------------------------------------------------------])
fi
AC_MSG_RESULT([yes])

# Make 'arch' variable available to 'make'
AC_SUBST([arch], [${arch}])

AM_INIT_AUTOMAKE()

AC_CONFIG_MACRO_DIRS([m4])

AC_PROG_CXX
AC_PROG_CC
AM_PROG_AS

AC_CONFIG_FILES(
    makefile
    src/makefile
)

AC_OUTPUT

echo -n "
--------------------------------------------------------------------------------

Grace was configured with the following configuration:

    Target architecture: ${arch}
    Target triplet: ${host}

    CC: ${CC}
    CXX: ${CXX}
    CCAS: ${CCAS}
    CFLAGS: ${CFLAGS}
    CXXFLAGS: ${CXXFLAGS}
    CCASFLAGS: ${CCASFLAGS}
    CPPFLAGS: ${CPPFLAGS}

Now execute 'make' to build Grace. If you have QEMU installed, you can run the
kernel with:

    qemu-system-i386 -kernel src/grace

If you want to change the configuration, execute '$0' again with
appropriate arguments.
"
