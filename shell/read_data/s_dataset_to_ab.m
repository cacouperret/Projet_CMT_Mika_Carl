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

