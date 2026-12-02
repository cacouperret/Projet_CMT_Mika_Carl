%% Lecture de Gs.csv : colonne 1 = annees, colonnes 2-6 = G pour SSP1 a SSP5
dossier = '~/Desktop/myfiles/CMT/Project/Projet_CMT_Mika_Carl/src_copy';
Gs = readmatrix(fullfile(dossier, 'Gs.csv'));

annees = Gs(:,1);
G      = Gs(:,2:6);                 % 36x5, une colonne par scenario
noms   = {'SSP1-1.9', 'SSP2-4.5', 'SSP3-7.0', 'SSP4-3.4', 'SSP5-8.5'};

%% Graphe : les 5 scenarios superposes
figure;
hold on;
for k = 1:size(G, 2)
    plot(annees, G(:,k), 'LineWidth', 1.5);
end
hold off;

xlabel('Annee');
ylabel('Calcification G');
title('Calcification selon les scenarios SSP');
legend(noms, 'Location', 'best');
grid on;