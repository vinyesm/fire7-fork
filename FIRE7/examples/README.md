FIRE7 examples
==============

This directory contains small, self-contained examples that demonstrate how to

- define integral families and kinematics in Mathematica,
- export `.start` files for topology information, and various other
  data files, to be used as inputs for the C++ FIRE,
- run the C++ FIRE in various modes and the MPI wrapper,
- use symmetry rule files, preferred masters and LiteRed bases,
- test manual rational/Thiele/Zippel/Newton reconstruction, and
- benchmark more complicated non-planar topologies.

All relative paths below assume you are in the `FIRE7/` directory.

Running the FIRE examples
----------------------------------

- **Executables to use**: most `.config` files, e.g. `box.config`, can be run with e.g.
`bin/FIRE7 -c examples/box`. This runs the version of FIRE operating with rational
polynomials. There are also versions operating with prime fields
(`bin/FIRE7p` and `bin/FIRE7mp`) which need additional command line arguments
specifying numerical values of parameters (if not already specified in the config files).
Some examples involve the MPI wrapper, `bin/FIRE7_MPI`, which calls `bin/FIRE7p`
or `bin/FIRE7mp` under the hood.
  
- **Wrapper scripts**: many files without an extension (for example `examples/box`)
  are tiny shell scripts that just invoke the corresponding config file with
  sensible defaults. They are meant to be executed directly:
  - `./examples/box`
  - `./examples/doublebox`
  - `./examples/v2`

Results are usually written under `tests/outputs/*.tables` (see each `.config`
for the exact output name).

Mathematica notebooks
---------------------

- **`box.nb`** – Mathematica example of a massless one-loop box; defines
  propagators and integrals, exports `box.start` / `box.m`, runs reduction,
  and shows how to use symmetry rules.
- **`doublebox.nb`** – massless planar two-loop double-box example; exports
  the start file, calls C++ FIRE, loads the reduction results, and shows
  how to use LiteRed rules.
- **`v2.nb`** – non-planar two-loop vertex example (`v2` family).
- **`pentabox.nb`** – planar five-point two-loop pentabox topology.
- **`reconstruct.nb`** – demonstrates how to call the C++ back-end on the box
  example for many parameter points and then perform reconstruction of the
  final tables from within Mathematica.
- **`manualReconstructionExample.nb`** – explains low-level use of
  reconstruction tools for advanced users which wish to schedule the
  IBP runs manually then call various reconstruction algorithms (Newton,
  Thiele, Zippel, etc.) to obtain final analytic results.
- **`b1/b1.nb`** and **`b1-cut.nb`** – more involved box-like example with
  higher-rank numerators and cuts. `b1-cut.nb` exports a start file without
  any "restrictions", i.e. rules for setting certain subsectors to zero.
  The resulting start file is meant to be used for IBP on cuts using the
  `#positive` option in config files.

Basic box examples (`box*`)
---------------------------

The simplest family is the massless box. The main files are:

- **`box.nb`** – Mathematica setup and export (see above).
- **`box.start`** – exported start file defining the box topology and IBP setup.
- **`box.m`** – list of integrals to be reduced.
- **`box.config`** – C++ FIRE config for a simple box reduction.
- **`box`** – wrapper script that runs `bin/FIRE7 -c examples/box`.

Several variants of the same topology illustrate different features:

- **`boxr` / `boxr.rules` / `boxr.config`** – scripts and configs for box reduction
  using an explicit symmetry rule file created by the notebook `box.nb`.
- **`box_masters.m`** and **`boxm.config`** – example of providing an explicit
  list of preferred masters via the `#masters` directive.
- **`boxc.m`** and **`boxc.config`** – demonstrates reducing linear combinations
  of integrals in the former file.
- **`box3.m`** and **`box3.config`** – another set of integrals on the box
  family used by the prime-based reconstruction scripts (see below).
- **`boxs.start`** – an additional `.start` file produced from `box.nb`
  including user-supplied symmetries.
- **`box_split.config`**, **`box_split_part2.config`**  –
  demonstrate splitting the reduction into parts and recombining tables.
- **`box.combinations`** - contains one linear combination of integrals, to be
  reduced against an IBP table (produced separately) by `bin/combine`.

Double-box examples (`doublebox*`)
----------------------------------

The double-box family demonstrates two-loop reductions and serves as a base for
many reconstruction and MPI examples.

Core files:

- **`doublebox.nb`** – Mathematica setup for the massless planar double box.
- **`doublebox.start`**, **`doublebox.m`** – start file and integrals.
- **`doublebox.config`** – standard C++ config for the double-box family.
- **`doublebox`** – wrapper script running `bin/FIRE7 -c examples/doublebox`.

Further variants:

- **`doubleboxr` / `doubleboxr.config`** – reduction with symmetry rules.
- **`doubleboxrp` / `doubleboxrp.config`** – reduction with symmetry rules and
  preferred masters.
- **`doublebox_benchmark.config`** – a configuration with slightly different
  settings, for a particular benchmark.
- **`doubleboxN.config`**, **`doubleboxN2.config`**, **`doublebox3N.config`,
  `doublebox3Nc.config`** – alternative configs for the same topology used in
  reconstruction and performance tests.
- **`doublebox2.config`**, **`doublebox2`** – setup used in Zippel / Newton
  reconstruction scripts (see `doublebox2_zippel*.sh`), keeping two of three
  variables analytic while setting a third variable to 1.
- **`doubleboxr`, `doubleboxr.config`, `doublebox.rules`** –
  illustrate the use of symmetry rules.
- **`doubleboxl`, `doublebox.sbases`, `doublebox.lbases`, `doubleboxl.config`** –
  illustrate the use of LiteRed rules.
- **`doublebox.preferred`, `doublebox.masters`** – example files for preferred
  masters and pre-tabulated masters for the double-box.
- **`doublebox-rank4.m`, `doublebox-rank4.config`, `doublebox-rank4-sym.config`** –
   higher-rank double-box example (rank‑4 numerators).
- **`doublebox-rank4.plan`, `doublebox-rank4-sym.plan`** – advanced, yet
  undocumented configurations for manually adjusting seed integrals.

Vertex examples (`v2`, `v2l`)
-----------------------------

- **`v2.nb`** – Mathematica notebook for a non-planar two-loop vertex topology.
- **`v2.start`**, **`v2.m`** – start file and integrals.
- **`v2.config`** – config file for C++ FIRE.
- **`v2`** – wrapper script to run FIRE with the `v2` config.
- **`v2.rules`**, **`v2.lbases`**, **`v2.sbases`** – rule and
  basis files for the vertex example.
- **`v2l` / `v2l.config`** – the same vertex example but using LiteRed
  information (`l` stands for LiteRed).

Pentabox example (`pentabox*`)
------------------------------

- **`pentabox.nb`** – Mathematica example of a two-loop five-point pentabox.
- **`pentabox.start`**, **`pentabox.m`** – start file and integrals.
- **`pentabox.masters`** – list of master integrals for this family.
- **`pentabox.config`** – C++ config, including multiple `#masters` ranges,
  demonstrating how to split a large master list.
- **`pentabox`**, **`pentabox.sh`**, **`pentabox.start`** – scripts and data to
  run the pentabox reduction and compare its performance.

Advanced non-planar boxes (`nbox2w*`, `nb0/*`, `b1/*`)
------------------------------------------------------

The nbox2w is a non-planar double box massless diagram with three kinematical
variables and one external mass

- **`nbox2w.m`, `nbox2w.start`** – non-planar massive two-loop four-point example
  with four kinematic variables.
- **`nbox2w.config`** – C++ FIRE config that uses LiteRed bases (`nbox2w.lbases`),
  preferred integrals (`nbox2w.pref`), rules (`nbox2w.rules`) and a master
  list (`pr-nbox2w.m`).

The `nb0/` subdirectory contains a non-planar double box massless diagram
with three kinematical variables

- **`nb0-new.start`**, **`nb0.lbases`**, **`nb0.pref`** – start, LiteRed bases
  and preferred masters for this topology.
- **`nb0-full.config`**, **`nb0-de.config`**, **`nb0-deru.config`,
  `nb0-deru.m`, `derv-nb0.m`, `derw-nb0.m`, `intsde-nb0.m`,
  `intsde-nb0.tables`** – show different differential-equation and derivative
  setups for the same family.

The `b1/` subdirectory contains a pentaxox with higher-rank numerators and cut variants:

- **`b1/b1.start`, `b1/b1.m`, `b1/b1.lbases`, `b1/b1.pref`** – basic setup.
- **`b1/b1-high-rank.m`** – integrals with higher-rank numerators.
- **`b1/b1-cut.start`, `b1/b1-cut.plan`, `b1/b1-cut-trimmed.plan`,
  `b1/b1-cut.config`** – examples of working with cut integrals and trimmed
  plans.
- **`b1/b1-alt.plan`, `b1/b1-alt.config`, `b1/b1-8.m`** – alternative setups
  for the same topology.
- **`b1/README-b1-alt.txt`** – short note on running the `b1-alt` example under
  `FIRE7/` (via `bin/FIRE7np -c examples/b1/b1-alt ...`).

Prime field runs and reconstruction examples
---------------------------------------

Several examples in this directory illustrate how to reconstruct analytic
dependence on parameters from many numerical runs.

For the box and double-box families:

- **`run_box_prime`**, **`run_box_prime_exp`** – scripts that run the box
  reduction at many values of the space-time dimension `d` (and optionally
  values written in an exponentiated notation enabled by the `--large_variables`
  option) using the prime-field binary `bin/FIRE7p`.
- **`run_box_prime_mpi`** - script that uses the MPI wrapper to call `bin/FIRE7p`
  under the hood to produce numerical IBP tables and then reconstruct analytic
  results.
- **`reconstruct_box_prime.m`** – Mathematica script that applies
  `RationalReconstructTables` and `ThieleReconstructTables` to the tables
  computed by `run_box_prime*` and compares them with the reference
  `box.tables`.
- **`run_doublebox_prime`**, **`run_doublebox_primeN`** – analogous scripts for
  the double-box family, under slightly different configuration options.
- **`doublebox2_zippel.sh`**, **`doublebox2_zippel_alt.sh`**,
  **`doublebox2_zippel_mpi.sh`**, **`doublebox2_zippel_ds_mpi.sh`** – analogous
  MPI wrapper scripts for the double box family, under slightly different
  configuration options.

Mock and large-table reconstruction tests:

- **`mock.config`**, **`mock_reconstruct.wls`**, **`mock_zippel_test.sh`**,
  **`mock_zippel_test_large.sh`** –
  toy example used to test Zippel reconstruction on a simple univariate
  problem, using an external program (the `.wls` Wolfram language script
  mentioned above) to generate tables at numerical probe points.
- **`mockgraph5.config`**, **`mock_reconstruct_graph5.wls`**,
  **`graph5_zippel_test.sh`**, **`graph5.tables`** – synthetic examples
  used to compare reconstruction results against pre-generated
  `graph5.tables`. The script uses `bin/substitute` to trivially
  produce numerical IBP tables by substituting numerical values for
  the parameters in the analytic table `graph5.tables`, then perform
  reconstruction.
- **`mock_bench.config`**, **`mock_bench_reconstruct.wls`**,
  **`mock_bench.sh`** – benchmark scripts that run several reconstruction
  strategies (balanced Zippel with/without separation, balanced Newton) and
  compare the statistics such as the numbers of sample points used.
- **`large_table_one_var.config`**, **`large_table_one_var.tables`**,
  **`large_table_one_var_generate_data.wl`**, **`large_table_one_var.sh`** –
  example of reconstructing from a very large univariate table, for stress
  testing the MPI wrapper and reconstruction algorithms.

