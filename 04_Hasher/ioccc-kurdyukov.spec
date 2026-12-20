Name: ioccc-kurdyukov
Version: 2025
Release: alt1
Summary: Arithmetic puzzle solver from IOCCC
License: CC-BY-SA-4.0
Group: Other
URL: https://www.ioccc.org/2025/kurdyukov/
Source: %name-%version.tar.gz
BuildRequires: gcc

%description
Magic Equations, the IOCCC entry by Ilya Kurdyukov.

%prep
%setup -c

%build
gcc %optflags -std=gnu17 -O3 -o %name prog.c

%install
install -Dpm0755 %name %buildroot%_bindir/%name

%files
%_bindir/%name
%doc README.md