{ pkgs     ? import <nixpkgs> {}
, cmake    ? pkgs.cmake
, curl     ? pkgs.curl
, nasm     ? pkgs.nasm
, libxml2  ? pkgs.libxml2
, llvm     ? pkgs.llvm
, libclang ? pkgs.libclang
}:
pkgs.mkShell.override { stdenv = pkgs.clangStdenv; } {
  packages = [
    cmake
    curl
    nasm
    libxml2
    llvm
    libclang.lib
  ];
}
