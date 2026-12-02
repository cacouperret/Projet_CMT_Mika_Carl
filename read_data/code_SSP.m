<<<<<<< HEAD
=======

motifs = {
    'SSP1-1.9_2015-2100.csv'
    'SSP2-4.5_2015-2100.csv'
    'SSP3-7.0_2015-2100.csv'
    'SSP4-3.4_2015-2100.csv'
    'SSP5-8.5_2015-2100.csv'
    };
noms   = {'SSP1', 'SSP2', 'SSP3', 'SSP4', 'SSP5'};
annee_debut = 2015;
>>>>>>> 59f8485cba413d415e993e53a1b07016b3fa9574
annee_fin   = 2050;

%% 1. Read the 5 scenarios (one table per scenario)
resultats = cell(1, numel(noms));
for k = 1:numel(noms)
    try
        liste = dir(motifs{k});
        if isempty(liste)
            error('Aucun fichier "%s" dans %s', motifs{k}, pwd);
        end
        fichier = fullfile(liste(1).folder, liste(1).name);
        T = readtable(fichier);
        annee = T{:, 1};
        iCO2  = find(startsWith(T.Properties.VariableNames, 'CO2'), 1);
        pco2  = T{:, iCO2};
        masque = annee >= annee_debut & annee <= annee_fin;
        S = table(annee(masque), pco2(masque), 'VariableNames', {'Year', 'pCO2_ppm'});
        resultats{k} = S;
        fprintf('OK  %s  <-  %s  (%d lignes)\n', noms{k}, liste(1).name, height(S));
    catch ME
        fprintf(2, 'ECHEC  %s : %s\n', noms{k}, ME.message);
    end
end

%% 2. Build the matrix: column 1 = years, columns 2 to 6 = pCO2 (ppm) of SSP1 to SSP5
if any(cellfun(@isempty, resultats))
    error('Au moins un scenario n''a pas pu etre lu : matrice non construite.');
end

n = height(resultats{1});            % 36 for 2015-2050
M = zeros(n, 1 + numel(noms));
M(:,1) = resultats{1}.Year;
for k = 1:numel(noms)
    assert(isequal(resultats{k}.Year, M(:,1)), ...
           'Les annees different pour %s', noms{k});
    M(:,k+1) = resultats{k}.pCO2_ppm;
end

%% 3. Write the CSV for the C program (no header)
writematrix(M, 'pCO2s.csv', 'Delimiter', ',');
fprintf('Matrice %dx%d ecrite dans pCO2s.csv\n', size(M,1), size(M,2));