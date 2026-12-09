%% Extraction of desired table (summer)
T = readtable('dataset.csv');
isAstro  = strtrim(string(T.SpeciesUID)) == "Astroides calycularis";
isSummer = strtrim(string(T.Period)) == "June-July 2011";
T3 = T(isAstro & isSummer, :);

%% Slicing of desired vecotrs
x = T3.OmegaArgmeanCalculatedUsingCO2SYS;
y = T3.NetCalcRateCaCO3monthmggmonth;
valid = ~isnan(x) & ~isnan(y);
x = x(valid);
y = y(valid);

%% Fit robust linear regression (bisquare) such as G = a * omega + b 
mdl = fitlm(x, y, 'RobustOpts', 'bisquare');
a = mdl.Coefficients{2,1};
b = mdl.Coefficients{1,1};
writematrix([a b], 's_ab.csv');

% Figure
figure('Name', 'Summer');
scatter(x, y, 25, 'b', 'filled', 'MarkerFaceAlpha', 0.5);
hold on;
errorbar(om_site, G_mean, G_sem, 'ko', 'MarkerFaceColor', 'k', 'LineWidth', 1.2);
xx = linspace(min(x), max(x), 100);
plot(xx, a*xx + b, 'r-', 'LineWidth', 2);
yline(0, 'k--');
hold off;
xlabel('\Omega_{arag}');
ylabel('Net CaCO_3 Calcification Rate (mg/g/month)');
title(sprintf('Summer, june-july 2011 (a = %.2f, b = %.2f)', a, b));
legend({'replicats', 'moyenne \pm SEM par site', 'fit robuste'}, 'Location', 'southeast');