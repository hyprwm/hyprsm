{
  lib,
  stdenv,
  cmake,
  pkg-config,
  gtest,
  hyprtoolkit,
  hyprutils,
  libdrm,
  libxkbcommon,
  pixman,
  version ? "git",
  commit ? "",
  commitDate ? "",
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
    libxkbcommon
    pixman
  ];

  strictDeps = true;

  cmakeBuildType = if doCheck then "Debug" else "RelWithDebInfo";

  # there's no git in the sandbox
  cmakeFlags = [
    (lib.cmakeFeature "HYPRSM_COMMIT" commit)
    (lib.cmakeFeature "HYPRSM_COMMIT_DATE" commitDate)
  ];

  meta = {
    homepage = "https://github.com/hyprwm/hyprsm";
    description = "A system monitor for Wayland compositors";
    license = lib.licenses.bsd3;
    platforms = lib.platforms.linux;
    mainProgram = "hyprsm";
  };
}
