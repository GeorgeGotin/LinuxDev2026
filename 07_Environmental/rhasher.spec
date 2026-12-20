Name: rhasher
Version: 1.0
Release: alt1
Summary: Interactive hash calculator
License: BSD
Group: Other
Source: %name-%version.tar.gz
BuildRequires: gcc make librhash-devel libreadline-devel

%description
Interactive utility for calculating hashes.

%prep
%setup -q

%build
%configure
%make_build

%install
%makeinstall_std

%check
make check

%files
%_bindir/rhasher