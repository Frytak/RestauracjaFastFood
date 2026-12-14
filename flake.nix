{
  description = "Process and thread-based fast food restaurant simulation (OS project).";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-26.05";
    flake-parts.url = "github:hercules-ci/flake-parts";

    treefmt-nix = {
      url = "github:numtide/treefmt-nix";
      inputs.nixpkgs.follows = "nixpkgs";
    };

    pre-commit-hooks = {
      url = "github:cachix/pre-commit-hooks.nix";
      inputs.nixpkgs.follows = "nixpkgs";
    };
  };

  outputs =
    inputs@{ flake-parts, ... }:
    flake-parts.lib.mkFlake { inherit inputs; } {
      systems = [
        "x86_64-linux"
        "aarch64-linux"
        "aarch64-darwin"
        "x86_64-darwin"
      ];

      imports = [
        inputs.treefmt-nix.flakeModule
        inputs.pre-commit-hooks.flakeModule
      ];

      perSystem =
        {
          config,
          self',
          pkgs,
          ...
        }:
        let
          name = "restaurant";
          src = ./.;

          mkPackage =
            {
              buildType ? "Release",
              extraCmakeFlags ? [ ],
              dontStrip ? false,
            }:
            pkgs.stdenv.mkDerivation {
              pname = name;
              version = "0.1.0";
              inherit src dontStrip;

              nativeBuildInputs = with pkgs; [
                cmake
                ninja
                pkg-config
              ];

              hardeningDisable = pkgs.lib.optionals (buildType == "Debug") [ "fortify" ];

              cmakeFlags = [
                (pkgs.lib.cmakeFeature "CMAKE_BUILD_TYPE" buildType)
              ]
              ++ extraCmakeFlags;

              meta = {
                description = "Process and thread-based fast food restaurant simulation";
                mainProgram = "manager";
                platforms = pkgs.lib.platforms.linux;
              };
            };
        in
        {
          packages = {
            default = mkPackage { };
            debug = mkPackage {
              buildType = "Debug";
              dontStrip = true;
            };
            asan = mkPackage {
              buildType = "Debug";
              dontStrip = true;
              extraCmakeFlags = [
                (pkgs.lib.cmakeFeature "CMAKE_CXX_FLAGS" "-fsanitize=address,undefined -fno-omit-frame-pointer")
                (pkgs.lib.cmakeFeature "CMAKE_EXE_LINKER_FLAGS" "-fsanitize=address,undefined")
              ];
            };
          };

          apps = {
            default = {
              type = "app";
              program = "${self'.packages.default}/bin/manager";
              meta.description = "Run the restaurant simulation (manager process)";
            };
            debug = {
              type = "app";
              program = "${self'.packages.debug}/bin/manager";
              meta.description = "Run the restaurant simulation in Debug mode";
            };
            asan = {
              type = "app";
              program = "${self'.packages.asan}/bin/manager";
              meta.description = "Run the restaurant simulation with ASan and UBSan";
            };
          };

          devShells.default = pkgs.mkShell {
            inherit name;

            packages = with pkgs; [
              cmake
              ninja
              pkg-config
              clang-tools
              clang
              gdb
              valgrind
              catch2_3
              typst
              iproute2
              procps
            ];

            shellHook = config.pre-commit.installationScript;
          };

          checks = {
            # The artifact must at least build; `nix flake check` must never
            # pass on a project that does not.
            default = self'.packages.default;
            debug = self'.packages.debug;

            # A `tests` check (ctest in a runCommand) comes once tests/ has
            # something to run.
          };

          treefmt = {
            programs.nixfmt.enable = true;
            programs.deadnix.enable = true;
            programs.statix.enable = true;
            programs.clang-format.enable = true;
            programs.cmake-format.enable = true;
          };

          pre-commit.settings.hooks = {
            treefmt.enable = true;
            convco.enable = true;
          };
        };
    };
}
