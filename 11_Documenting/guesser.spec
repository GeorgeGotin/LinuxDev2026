Name: guesser
Version: 1.0
Release: alt2
Summary: Number guessing
License: BSD
Group: Other
Source: %name-%version.tar.gz

BuildRequires: gcc make gettext gettext-tools doxygen help2man

%description
Localized number guessing game with support for roman numerals.

%prep
%setup -q

%build
%configure --docdir=%_defaultdocdir/%name
%make_build

%install
%makeinstall_std
%find_lang %name

%check
test -s doxygen-doc/html/index.html
test -s guesser.1

%files -f %name.lang
%_bindir/%name
%_man1dir/%name.1*
%_defaultdocdir/%name