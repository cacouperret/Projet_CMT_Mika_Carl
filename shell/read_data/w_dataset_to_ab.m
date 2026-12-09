%% Extraction of desired table (winter)
T = readtable('dataset.csv');
isAstro  = strtrim(string(T.SpeciesUID)) == "Astroides calycularis";
isWinter = strtrim(string(T.Period)) == "Nov 2010-Mar 2011";
T3 = T(isAstro & isWinter, :);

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
writematrix([a b], 'w_ab.csv');
