{
  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
  };

  outputs = { nixpkgs, ... }:
  let
    supportedSystems = [ "x86_64-linux" ];
    eachSystem = nixpkgs.lib.genAttrs supportedSystems;
    llvm23Overlay = super: self: {
      llvmPackages = super.llvmPackages_23;
    };
  in {
    devShell = eachSystem (system:
      let
        pkgs = import nixpkgs {
          inherit system;
          overlays = [ llvm23Overlay ];
        };
      in import ./shell.nix {
        inherit pkgs;
      }
    );
  };
}
