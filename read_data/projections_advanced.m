time = 2015:2050;

for k = 1:numel(projs)
    T = projs{k};            % accolades { } : on récupère la table
    G = T{:,2};              % vecteur des valeurs de G

    figure;                  % une nouvelle fenêtre par graphique
    plot(time, G)
    xlabel('Année')
    ylabel('G')
    title(sprintf('Projection %d', k))
end

figure; hold on
for k = 1:numel(projs)
    plot(time, projs{k}{:,2})
end
hold off
xlabel('Année'); ylabel('G')
legend(arrayfun(@(k) sprintf('proj%d',k), 1:5, 'UniformOutput', false))