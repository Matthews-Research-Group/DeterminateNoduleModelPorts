%% Generate reference CSV files from the MATLAB kinetic model.
%
% These CSVs are consumed by the C++ tests in cpp/tests to verify that the
% C++ port reproduces the MATLAB reference implementation.
%
% Run from the repository root with a single MATLAB process:
%   matlab -batch "run('cpp/tools/generate_reference.m')"

clear all;
rng(123);

root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
addpath(fullfile(root, 'kineticmodel'));

outdir = fullfile(root, 'cpp', 'tests', 'reference');
if ~exist(outdir, 'dir')
    mkdir(outdir);
end

[metabolite_names, reaction_names, x0, ~, options] = Parameter_settings();
Vmax = Vmaxvalues();

% Deterministic algebraic test states (identical to the C++ side).
stateA = x0;                                % 60x1, all 28.89
stateB = 28.89 * (1 + 0.1 * sin((1:60)'));  % deterministic perturbation

%% Vmax values
write_name_value(fullfile(outdir, 'vmax.csv'), fieldnames(Vmax), struct2cell(Vmax));

%% Kinetic parameters at the representative Vmax
params = kineticparams(Vmax);
write_name_value(fullfile(outdir, 'params.csv'), fieldnames(params), struct2cell(params));

%% Test states
write_index_value_names(fullfile(outdir, 'stateA.csv'), stateA, metabolite_names);
write_index_value_names(fullfile(outdir, 'stateB.csv'), stateB, metabolite_names);

%% Flux and ODE right-hand side at the fixed test states
fluxA = nodModel_Flux(0, stateA, Vmax);
fluxB = nodModel_Flux(0, stateB, Vmax);
write_index_value_names(fullfile(outdir, 'fluxA.csv'), fluxA, reaction_names);
write_index_value_names(fullfile(outdir, 'fluxB.csv'), fluxB, reaction_names);

odeA = nodModel_ODE(0, stateA, Vmax);
odeB = nodModel_ODE(0, stateB, Vmax);
write_index_value_names(fullfile(outdir, 'odeA.csv'), odeA, metabolite_names);
write_index_value_names(fullfile(outdir, 'odeB.csv'), odeB, metabolite_names);

%% Full steady-state simulation (baseline Vmax)
fprintf('Running baseline simulation...\n');
[~, X, FLUXss] = nodrunSimulation(Vmax, [0 20000], x0, options);
Xss = X(end, :)';
FLUXss = FLUXss(:);

write_index_value_names(fullfile(outdir, 'sim_Xss.csv'), Xss, metabolite_names);
write_index_value_names(fullfile(outdir, 'sim_FLUXss.csv'), FLUXss, reaction_names);

g = gcgn(FLUXss);   % FLUXss is 68x1, gcgn expects a column vector
write_index_value(fullfile(outdir, 'sim_gcgn.csv'), g);

fprintf('Reference files written to %s\n', outdir);

%% Local helpers
function write_name_value(path, names, values)
    fid = fopen(path, 'w');
    for i = 1:numel(names)
        v = values{i};
        fprintf(fid, '%s,%.17g\n', names{i}, v);
    end
    fclose(fid);
end

function write_index_value_names(path, values, names)
    fid = fopen(path, 'w');
    for i = 1:numel(values)
        fprintf(fid, '%d,%s,%.17g\n', i, names{i}, values(i));
    end
    fclose(fid);
end

function write_index_value(path, values)
    fid = fopen(path, 'w');
    for i = 1:numel(values)
        fprintf(fid, '%d,%.17g\n', i, values(i));
    end
    fclose(fid);
end
