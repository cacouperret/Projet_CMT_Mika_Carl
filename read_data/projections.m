debut_date = 2015;
fin_date = 2050;
time = debut_date:fin_date;

proj1 = readtable('calcification.csv');
proj1 = proj1{:,2};

plot(time,(proj1))
xlabel('Année')
ylabel('G')