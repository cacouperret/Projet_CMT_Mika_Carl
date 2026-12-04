%% Read Gs.csv : column 1 = years, columns 2-6 = G for SSP1-SSP5
Gs = readmatrix('Gs.csv');

%% Vector slicing according to desired Gs
annees = Gs(:,1);
G      = Gs(:,2:6);
noms   = {'SSP1-1.9', 'SSP2-4.5', 'SSP3-7.0', 'SSP4-3.4', 'SSP5-8.5'};

%% Graph : superposition of the 5 scenarios
figure;
hold on;
for k = 1:size(G, 2)
    plot(annees, G(:,k), 'LineWidth', 1.5);
end
hold off;
xlabel('Years');
ylabel('Net calcification rate G [mg CaCO_3 g^{-1} month^{-1}]');
legend(noms, 'Location', 'southwest');
grid on;

%% Export graph as a .png file
exportgraphics(gcf, 'projections.png', 'Resolution', 300);