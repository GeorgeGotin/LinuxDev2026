Name: maze
Version: 1.0
Release: alt1
Summary: Maze generator
License: BSD
Group: Other
Source: %name-%version.tar.gz
Patch1: diff_1.patch
Patch2: diff_2.patch
Patch3: diff_3.patch
BuildRequires: gcc make patch

%description
Maze generator with patches

%prep
%setup -q -c
cp %{PATCH1} %{PATCH2} %{PATCH3} .

%build
%make_build

%install
install -d %buildroot%_bindir
install -m 0755 maze maze_1 maze_2 maze_3 %buildroot%_bindir/

%files
%_bindir/maze
%_bindir/maze_1
%_bindir/maze_2
%_bindir/maze_3