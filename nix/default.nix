{
  lib,
  stdenv,
  cmake,
  pkg-config,
  gtest,
  hyprtoolkit,
  hyprutils,
  libdrm,
  pixman,
  version ? "git",
  doCheck ? false,
}:
let
  inherit (lib.strings) optionalString;
in
stdenv.mkDerivation {
  pname = "hyprsm" + optionalString doCheck "-with-tests";
  inherit version doCheck;

  src = ../.;

  nativeBuildInputs = [
    cmake
    pkg-config
  ];

  buildInputs = [
    gtest
    hyprtoolkit
    hyprutils
    libdrm
    pixman
  ];

  strictDeps = true;

  cmakeBuildType = if doCheck then "Debug" else "RelWithDebInfo";

  meta = {
    homepage = "https://github.com/hyprwm/hyprsm";
    description = "A system monitor for Wayland compositors";
    license = lib.licenses.bsd3;
    platforms = lib.platforms.linux;
    mainProgram = "hyprsm";
  };
}
