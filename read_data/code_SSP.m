
motifs = {
    'SSP1-2.6_2015-2100.csv'
    'SSP2-4.5_2015-2100.csv'
    'SSP3-7.0_2015-2100.csv'
    'SSP4-3.4_2015-2100.csv'
    'SSP5-8.5_2015-2100.csv'
    };
noms   = {'SSP1', 'SSP2', 'SSP3', 'SSP4', 'SSP5'};
annee_debut = 2015;
annee_fin   = 2050;

resultats = cell(1, numel(noms));   % cell de 5 colonnes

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

        resultats{k} = S;           % stocke dans la colonne k
        fprintf('OK  %s  <-  %s  (%d lignes)\n', noms{k}, liste(1).name, height(S));
    catch ME
        fprintf(2, 'ECHEC  %s : %s\n', noms{k}, ME.message);
    end
end