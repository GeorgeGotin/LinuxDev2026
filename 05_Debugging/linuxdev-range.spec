Name:           linuxdev-range
Version:        1.0
Release:        alt1
Summary:        Range like python
License:        BSD
Group:          Other
Source:         %name-%version.tar.gz
BuildRequires:  gcc make

%description
Print range like python

%prep
%setup -c

%build
make

%install
install -Dpm0755 range "%{buildroot}%{_bindir}/range"

%files
%{_bindir}/range