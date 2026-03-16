{
  description = "Ladybird browser development environment";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    nix-environments.url = "github:nix-community/nix-environments";
  };

  outputs = { self, nixpkgs, nix-environments }:
    let
      system = "x86_64-linux";
      pkgs = import nixpkgs { inherit system; };
    in
    {
      devShells.${system}.default = pkgs.mkShell {
        inputsFrom = [
          (nix-environments.devShells.${system}.ladybird or
           (pkgs.ladybird.override (prev: {
             skia = prev.skia.overrideAttrs (prevSkia: {
               gnFlags = prevSkia.gnFlags ++ [ "extra_cflags_cc=[\"-frtti\"]" ];
             });
           })))
        ];

        packages = with pkgs; [
          ccache
          clang-tools
          nodePackages.prettier
          icu
          # Additional missing packages
          fmt
          cpptrace
        ];

        NIX_LDFLAGS = "-lGL";

        shellHook = ''
          echo "Ladybird development environment loaded"
          echo "Run: cmake -GNinja -BBuild/release && ninja -C Build/release"
        '';
      };
    };
}
