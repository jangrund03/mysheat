#!/bin/bash

# -=-=-=-=-	CLRS -=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=- #

DEF_COLOR='\033[0;39m'
BLACK='\033[0;30m'
RED='\033[1;91m'
GREEN='\033[1;92m'
YELLOW='\033[0;93m'
BLUE='\033[0;94m'
MAGENTA='\033[0;95m'
CYAN='\033[0;96m'
GRAY='\033[0;90m'
WHITE='\033[0;97m'

printf ${BLUE}"\n-------------------------------------------------------------\n"${DEF_COLOR};
printf ${YELLOW}"\n\t\tTEST CREATED BY: "${DEF_COLOR};
printf ${CYAN}"GEMARTIN\t\n"${DEF_COLOR};
printf ${BLUE}"\n-------------------------------------------------------------\n"${DEF_COLOR};

rm -rf traces.txt
rm -rf 0

# -=-=-=-=-	Control errors -=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=- #

FILE=$PWD/push_swap
FICHERO=test_check.txt

if [ -f "$FILE" ]; then
	echo -n
else
	printf "${RED}NO EXIST PUSH_SWAP PROGRAM ${DEF_COLOR}\n";
	exit 0
fi

if [ $1 == -v ];then
if [ -z "$2" ];then
	n=500;
else
	n=$2;
fi
ARG=$(seq -250 249 | shuf | tr '\n' ' '); ./push_swap $ARG | ./pro_checker $ARG
exit 0
fi

if [ $1 == -v2 ];then
ARG=$2; ./push_swap $ARG | ./pro_checker $ARG
exit 0
fi

printf ${BLUE}"\n-------------------------------------------------------------\n\n"${DEF_COLOR};
printf ${BLUE}"\n\t\t  Random test with big nums\t\t\n"${DEF_COLOR};
printf ${BLUE}"\n-------------------------------------------------------------\n\n"${DEF_COLOR};

ARG=$(seq -2147483648 -2147483149 | shuf | tr '\n' ' ')
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq -2147483648 -2147483149 | shuf | tr '\n' ' ')
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq 0 499 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq 0 499 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq 0 499 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq 0 498 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq 0 497 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq 0 497 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq -1 498 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq 5000 5499 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq 50000 50499 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq 50000 50499 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq 500000 500499 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq 5000000 5000499 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq 50000000 50000499 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq 0 450 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq 250 720 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq 10000 10479 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq 100 450 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq -500 -50 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq -500 -9 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi

ARG=$(seq 100 599 | shuf | tr '\n' ' ');
N=$(./push_swap $ARG | wc -l)
if [ $N -lt 5500 ]; then
	printf "${GREEN}[OK][5/5]${DEF_COLOR}";
elif [ $N -gt 5500 ] && [ $N -lt 7000 ]; then
	printf "${YELLOW}[OK][4/5]${DEF_COLOR}";
elif [ $N -gt 7000 ] && [ $N -lt 8500 ]; then
	printf "${RED}[KO][3/5]${DEF_COLOR}";
elif [ $N -gt 8500 ] && [ $N -lt 10000 ]; then
	printf "${RED}[KO][2/5]${DEF_COLOR}";
elif [ $N -gt 11500 ]; then
	printf "${RED}[KO][1/5]${DEF_COLOR}";
fi
S=$(./push_swap $ARG | ./checker_linux $ARG)
if [ $S == "OK" ]; then
	printf "${GREEN} [OK]${DEF_COLOR}\n";
else
	printf "${RED} [KO]${DEF_COLOR}\n";
fi