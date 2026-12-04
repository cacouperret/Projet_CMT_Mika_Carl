%% Lecture de Gs.csv : colonne 1 = annees, colonnes 2-6 = G pour SSP1 a SSP5
Gs = readmatrix('Gs.csv');

%% Slicing des vecteurs selon Gs
annees = Gs(:,1);
G      = Gs(:,2:6);
noms   = {'SSP1-1.9', 'SSP2-4.5', 'SSP3-7.0', 'SSP4-3.4', 'SSP5-8.5'};

%% Graphe : les 5 scenarios superposes
figure;
hold on;
for k = 1:size(G, 2)
    plot(annees, G(:,k), 'LineWidth', 1.5);
end
hold off;
xlabel('Années');
ylabel('Net calcification rate G [mg/g/month]');
legend(noms, 'Location', 'southwest');
grid on;

%% Export du graphique en png

exportgraphics(gcf, 'projections.png', 'Resolution', 300);