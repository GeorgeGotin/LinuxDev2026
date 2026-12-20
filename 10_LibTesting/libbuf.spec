Name: libbuf
Version: 1.0
Release: alt1
Summary: growable-buf
License: Unlicense
Group: Other
Source: %name-%version.tar.gz
BuildRequires: gcc make pkg-config libcheck-devel

%description
growable-buf with tests

%package devel
Summary: growable-buf with tests
Group: Other
Requires: %name = %version-%release

%description devel
Header and linker files for growable-buf

%prep
%setup -q

%build
%configure
%make_build

%check
make check

%install
%makeinstall_std
rm -f %buildroot%_libdir/libbuf.la

%files
%_libdir/libbuf.so.0*
%doc UNLICENSE

%files devel
%_libdir/libbuf.so
%_includedir/buf.h