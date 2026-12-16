{
  lib,
  inputs,
  self,
}:
let
  mkDate =
    longDate:
    (lib.concatStringsSep "-" [
      (builtins.substring 0 4 longDate)
      (builtins.substring 4 2 longDate)
      (builtins.substring 6 2 longDate)
    ]);

  version = lib.removeSuffix "\n" (builtins.readFile ../VERSION);
  commit = inputs.self.shortRev or "dirty";
  commitDate = mkDate (inputs.self.lastModifiedDate or "19700101");
in
{
  default = inputs.self.overlays.hyprsm;

  hyprsm-with-deps = lib.composeManyExtensions [
    inputs.aquamarine.overlays.default
    inputs.hyprgraphics.overlays.default
    inputs.hyprtoolkit.overlays.default
    inputs.hyprutils.overlays.default
    self.overlays.hyprsm
  ];

  hyprsm = final: prev: {
    hyprsm = prev.callPackage ./default.nix {
      stdenv = prev.gcc16Stdenv;
      version = version + "+date=" + commitDate + "_" + commit;
      inherit commit commitDate;
    };

    hyprsm-with-tests = final.hyprsm.override {
      doCheck = true;
    };
  };
}
