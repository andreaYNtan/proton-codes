"""Generate PMC track banks from the track_generator build directory."""
import argparse
from pathlib import Path
import subprocess

ENERGIES = [20, 40, 60, 80, 100, 120, 140, 160, 180, 200, 220, 240, 250]
MARKER = b"* G4Track Information"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("medium", choices=["G4_WATER", "G4_AIR", "G4_BONE_CORTICAL_ICRP", "LUNG"])
    parser.add_argument("--output-dir", type=Path, default=Path("tracks"))
    parser.add_argument("--ntracks", type=int, default=4000)
    parser.add_argument("--energies", nargs="+", type=int, choices=ENERGIES, default=ENERGIES)
    args = parser.parse_args()
    if args.ntracks < 1:
        parser.error("--ntracks must be positive")
    executable = Path("track_generator").resolve()
    if not executable.is_file():
        parser.error("Run from track_generator_build, after compiling track_generator")
    args.output_dir.mkdir(parents=True, exist_ok=True)
    for energy in args.energies:
        name = f"{energy}MeV_{args.medium}"
        macro = args.output_dir / (name + ".mac")
        bank = args.output_dir / ("pre-" + name)
        raw = args.output_dir / ("pre-" + name + ".temp")
        err = args.output_dir / (name + ".stderr.log")
        partial = args.output_dir / ("pre-" + name + ".partial")
        if any(f.exists() for f in (macro, bank, raw, err, partial)):
            raise FileExistsError(f"Existing output for {name}; choose a new output directory.")
        macro.write_text(f"""/control/verbose 0
/run/verbose 0
/tracking/verbose 2

/run/initialize

/track_generator/mat {args.medium}

/gun/particle proton
/gun/energy {energy} MeV
/gun/direction 0.0 0.0 1.0
/gun/position 0 0 0

/run/beamOn {args.ntracks}
""")
        print(f"Generating {args.ntracks} tracks: {name}", flush=True)
        with raw.open("wb") as out, err.open("wb") as errors:
            subprocess.run([str(executable), str(macro.resolve())], stdout=out,
                           stderr=errors, check=True)
        # The original GNU sed command discarded everything through the first
        # banner line, then retained the rest of the output without alteration.
        banners = starts = 0
        material_confirmed = False
        with raw.open("rb") as source, partial.open("wb") as output:
            for line in source:
                if line.strip() == f"Track generator material: {args.medium}".encode():
                    material_confirmed = True
                if line.startswith(MARKER):
                    banners += 1
                    if banners == 1:
                        continue
                if banners:
                    if line.lstrip().startswith(b"initStep"):
                        starts += 1
                    output.write(line)
        if not material_confirmed or banners != args.ntracks or starts != args.ntracks:
            raise RuntimeError(f"Unexpected output for {name}: material confirmed={material_confirmed}, "
                               f"banners={banners}, initStep={starts}, expected={args.ntracks}. "
                               f"Raw output and stderr retained; inspect {raw} and {err}.")
        partial.rename(bank)
        raw.unlink()
        print(f"Saved {bank}", flush=True)


if __name__ == "__main__":
    main()
