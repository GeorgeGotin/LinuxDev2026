Name: linuxdev-safemove
Version: 1.0
Release: alt1
Summary: File moving utility with optional protection
License: BSD
Group: Other
Source: %name-%version.tar.gz
BuildRequires: gcc make

%description
Moves infile to outfile

%prep
%setup -c

%build
make

%install
install -Dpm0755 move %buildroot%_bindir/move
install -Dpm0755 libprotect.so %buildroot%_libdir/%name/libprotect.so
install -Dpm0755 safemove %buildroot%_bindir/safemove

%files
%_bindir/move
%_bindir/safemove
%dir %_libdir/%name
%_libdir/%name/libprotect.so
%doc README