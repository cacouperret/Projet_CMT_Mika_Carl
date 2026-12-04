files = {'SSP1-1.9_2015-2100.csv', 'SSP2-4.5_2015-2100.csv', ...
            'SSP3-7.0_2015-2100.csv', 'SSP4-3.4_2015-2100.csv', ...
            'SSP5-8.5_2015-2100.csv'};
year_start = 2015;
year_end   = 2050;

%% Matrix: column 1 = years, columns 2-6 = pCO2 (ppm) of SSP1 to SSP5
for k = 1:numel(files)
    T = readtable(files{k});
    iCO2 = find(startsWith(T.Properties.VariableNames, 'CO2'), 1);
    ok = T{:,1} >= year_start & T{:,1} <= year_end;

    if k == 1
        M = T{ok,1}; % first column is the years, taken from SSP1
    end
    assert(isequal(M(:,1), T{ok,1}), 'Years differ in %s', files{k});
    M(:,k+1) = T{ok,iCO2};
end

%% Creation of a .csv file for the .c file (no header)
writematrix(M, 'pCO2s.csv');
fprintf('Matrice %dx%d ecrite dans pCO2s.csv\n', size(M,1), size(M,2));
