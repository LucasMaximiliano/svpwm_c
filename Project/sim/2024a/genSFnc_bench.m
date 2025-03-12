specs = legacy_code('initialize');
specs.SFunctionName = 'compute_on_time_bench';
specs.OutputFcnSpec = 'void compute_on_time_bench(double y1[3], double u1[3], double u2)';
specs.SourceFiles = {'testbench.c'};
specs.HeaderFiles = {'config.h', 'testbench.h'};
specs.SrcPaths = {'../../src'};
specs.IncPaths = {'../../src'};
legacy_code('generate_for_sim', specs, '-lm');