Name: guesser
Version: 1.0
Release: alt1
Summary: Number guessing game
License: BSD
Group: Other
Source: %name-%version.tar.gz
BuildRequires: gcc make gettext gettext-tools

%description
Localized number guessing game.

%prep
%setup -q

%build
%configure
%make_build

%install
%makeinstall_std
%find_lang %name

%files -f %name.lang
%_bindir/guesser