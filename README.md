# Impact from pCO2 on the calcifiction rate in water 

## Project Description

Our project provides a graphical representation of the impact of CO2 concentration (pCO2) on calcification rates (G) of a specific coral species (Astroides calycularis) based on the five SSP scenarios up to 2050. This illustrates the degradation of corals according to the specific SSP trajectory being followed.
  
### Input files

Our input data consist of five SSP scenarios from 2015 to 2100 and one experimental dataset linking pCO2 with calcification rate G. All of them are csv files. 

### Output files

The output of our program consists of:
- A "pCO2s.csv" representing a 36x6 matrix. The first column describes the 2015-2050 year span. The five remaining describe the yearly pCO2 values for each SSP scenario.
- A "omegas.csv" representing a 36x6 matrix. The first column describes the 2015-2050 year span. The five remaining describe the yearly omega_aragonite values for each SSP scenario.
- A "s_ab.csv" and a "w_ab.csv", both representing a value pair. They contain the parameters a and b for the experimental linear regression obtained, respectively for the summer and the winter scenarios
- Two "Gs.csv", representing a 36x6 matrix. The first column describes the 2015-2050 year span. The five remaining describe the yearly G values for each SSP scenario.
- Two graphs "projections.png", showing the decline in calcification rate from 2015 to 2050 under the five different SSP scenarios. One is a summer scenario with relatively high temperatures and the other one is a winter scenario with relatively low temperatures.

### Report

Templates for .tex and .odt formats are provided in `docs/`. The formatting can be changed, but the sections should remain the same. The final report should be placed in `docs/` as `report.pdf`.

## Running the program

### Dependencies

Operating system
- Linux - Ubuntu 20.04.6 LTS (Focal Fossa), bash shell

Programs
- MATLAB : R2021b 
- C: gcc 9.4.0, compiled with -Wall -O2 -lm
- Bash and standard Linux tools: cp, mkdir

External packages
- MATLAB : Statistics and Machine Learning Toolbox (already available)

- C: none. Only the C standard library is used (<stdio.h>, <math.h>);
  the math library is linked with -lm.

### Build

C programs are compiled using "gcc". Everything is automated by the script `bin/s_script.sh` for summer-related plots and `shell/w_script.sh` for winter-related plots.

### Execute

You first have to make sure that you are in the right directory.
For that, copy/paste the following line in a new terminal and press enter :
```basch
cd bin
```
Now, depending on the desired scenario, execute one of the line.

Summer scenario :
```basch
chmod +x s_script.sh && ./s_script.sh
```
Winter scenario: 
```basch
chmod +x w_script.sh && ./w_script.sh
```

Execution should take about 30 seconds.

## Contributors

- Mika Tiemann 
- Carl Perret

## Acknowledgments

### Data sources

Dataset used for linear regression :

[Prada et al.] (2024): [Seawater carbonate chemistry and mortality and net calcification rates of Mediterranean scleractinian corals] [dataset]. PANGAEA, https://doi.org/10.1594/PANGAEA.972144

SSP Scenarios :

[Meinshausen et al.] (2020): [The shared socio-economic pathway (SSP) greenhouse gas concentrations and their extensions to 2500] [dataset]. University of Melbourne, https://greenhousegases.science.unimelb.edu.au

### Code

The code in file pCO2_to_omega.c has been widely inspired by one of the CO2SYS programs that can be found with :
https://github.com/mvdh7/PyCO2SYS/tree/main/PyCO2SYS/solve

The LLM Claude helped us in many ways, by :
- debugging and simplifying existing code
- answering questions about comprehension problems
- offering alternative methods of solving a problem
- writing a base for the shell programs 

However, it has not explicitly written large chunks of code (except for the shell part) or functions by itself.
