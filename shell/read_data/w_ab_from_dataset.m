T = readtable('dataset.csv');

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

writematrix([a b], 'w_ab.csv');