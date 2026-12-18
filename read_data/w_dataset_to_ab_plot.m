%% Extraction of desired table (summer)
T = readtable('dataset.csv');
isAstro  = strtrim(string(T.SpeciesUID)) == "Astroides calycularis";
isWinter = strtrim(string(T.Period)) == "Nov 2010-Mar 2011";
T3 = T(isAstro & isWinter, :);

%% Slicing of desired vectors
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

%% Mean +- SEM per site (a site = one omega value shared by its replicates)
[g, om_site] = findgroups(round(x, 4));
G_mean = splitapply(@mean, y, g);
G_sem  = splitapply(@(v) std(v) / sqrt(numel(v)), y, g);

%% Figure
figure('Name', 'Winter');
scatter(x, y, 25, 'b', 'filled', 'MarkerFaceAlpha', 0.5);
hold on;
errorbar(om_site, G_mean, G_sem, 'ko', 'MarkerFaceColor', 'k', ...
         'MarkerSize', 5, 'LineWidth', 1.2, 'CapSize', 6);
xx = linspace(min(x), max(x), 100);
plot(xx, a*xx + b, 'r-', 'LineWidth', 2);
yline(0, '--', 'Color', [0.5 0.5 0.5], 'LineWidth', 1, 'HandleVisibility', 'off');
hold off;

xlim([0.7 4.5]);  xticks(1:0.5:4.5);
ylim([-125 35]);  yticks(-100:20:20);
box on;

xlabel('Omega_{arag}');
ylabel('Net CaCO_3 Calcification Rate (mg/g/month)');
title(sprintf('Winter, november-march 2011 (a = %.2f, b = %.2f)', a, b));
legend({'replicates', 'mean \pm SEM per site', 'robust fit'}, 'Location', 'southeast');