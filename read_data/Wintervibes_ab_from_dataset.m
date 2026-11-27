% Regression robuste G ~ Omega_arag : Astroides calycularis, ETE uniquement
% (periode "June-July 2011", T = 23.5 C)

T = readtable('dataset.csv');

% Filtrage par nom plutot que par indice de ligne (T(148:end,:)) :
% plus sur, et on garde la colonne Period (supprimee dans ton code d'origine).
isAstro  = strtrim(string(T.SpeciesUID)) == "Astroides calycularis";
isSummer = strtrim(string(T.Period))     == "Nov 2010-Mar 2011";
T3 = T(isAstro & isSummer, :);

x = T3.OmegaArgmeanCalculatedUsingCO2SYS;
y = T3.NetCalcRateCaCO3monthmggmonth;
valid = ~isnan(x) & ~isnan(y);
x = x(valid);
y = y(valid);

% Fit lineaire robuste (bisquare)
mdl = fitlm(x, y, 'RobustOpts', 'bisquare');
a = mdl.Coefficients{2,1};   % pente
b = mdl.Coefficients{1,1};   % ordonnee a l'origine
omega0 = -b / a;             % Omega pour lequel G = 0

% Moyenne +/- erreur standard par site (un site = une valeur d'Omega)
[g, om_site] = findgroups(x);
n_site = splitapply(@numel, y, g);
G_mean = splitapply(@mean, y, g);
G_sem  = splitapply(@(v) std(v)/sqrt(numel(v)), y, g);
G_sem(n_site < 2) = NaN;     % SEM non defini si n = 1

fprintf('Winter vibes (Nov 2010-Mar 2011) : n = %d points, %d valeurs d''Omega\n', numel(x), numel(om_site));
fprintf('a = %.4f, b = %.4f, Omega0 (G = 0) = %.3f\n', a, b, omega0);
fprintf('G predit a Omega_min = %.2f : %.1f ; a Omega_max = %.2f : %.1f mg/g/mois\n', ...
        min(x), a*min(x)+b, max(x), a*max(x)+b);
disp(table(om_site, n_site, G_mean, G_sem, ...
     'VariableNames', {'Omega', 'n', 'G_moyen', 'SEM'}));

% Figure
figure('Name', 'Winter vibes');
scatter(x, y, 25, 'b', 'filled', 'MarkerFaceAlpha', 0.5);
hold on;
errorbar(om_site, G_mean, G_sem, 'ko', 'MarkerFaceColor', 'k', 'LineWidth', 1.2);
xx = linspace(min(x), max(x), 100);
plot(xx, a*xx + b, 'r-', 'LineWidth', 2);
yline(0, 'k--');
hold off;
xlabel('\Omega_{arag}');
ylabel('Net CaCO_3 Calcification Rate (mg/g/month)');
title(sprintf('Ete, juin-juillet 2011 (a = %.2f, b = %.2f)', a, b));
legend({'replicats', 'moyenne \pm SEM par site', 'fit robuste'}, 'Location', 'southeast');