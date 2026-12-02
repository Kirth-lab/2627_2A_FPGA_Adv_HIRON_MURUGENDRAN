# 2627_2A_FPGA_Adv_HIRON_MURUGENDRAN

## TP FPGA Avancé

Prise en main de Nios V puis réalisation d'un chenillard dans le cadre de TPs de majeur informatique.
Réalisation d'un projet avec une partie **Niveau à bulles** et une partie reprenant le projet de Mineure FPGA **Écran magique**, en utilisant l'accéléromètre ADXL345 présent sur la carte de programmation. 



## Matériel

- Carte FPGA : cyclone V soC FPGA 5CSEBA6U23I7NDK, avec un accéléromètre ADXL345
- Langage de programmation : VHDL
- Logiciels utilisés : 
    - **VSCode** pour la création des dossiers pour le projet
    - **Quartus** pour la compilation du projet
    - **Platform Designer** pour créer le SOPC pour le projet
    - **RiscFree** pour le code en C
    - **Modelsim** pour la simulation.

## Création du projet

On crée 5 dossiers dans un dossier réservé pour le projet. Les dossiers sont : 
- `rtl`, qui contient les codes VHDL et Verilog du projet
- `synt`, qui contient le projet Quartus pour le projet (fichiers `.qpf`et `.qsf`)
- `sim`, qui contient les fichiers de simulation sur Modelsim
- `sopc`, qui contient le soft-processeur créé sur Platform Designer
- `soft`, qui contient le code C exécuté par le soft-processeur

## Création du SOPC

On utilise le logiciel **Platform Designer** pour la création du SOPC.
Voici le soft-processeur qui a été créé pour le projet, avec comme composants : 
- Clock
- Mémoire *On-Chip*
- Module JTAG UART
- PIO

Le code HDL a bien été généré sans erreurs sur Platform Designer.

## Quartus

Le code a bien été ajouté dans le fichier `tp_nios_v.vhd`. Le fichier `nios.qip`a été bien ajouté dans le projet. 

La licence a bien été ajoutée dans Quartus. 

## Création du projet soft

Le code a bien été ajouté dans le fichier `main.c`. L'analyse du code ne nous renvoie pas d'erreurs.

## Hello, world!

Le code nous renvoie bien un `Hello, world!` dans le terminal `niosv-shell` : 
![alt text](<chenillard.png>)


## Chenillard

Le code du chenillard est disponible dans le fichier `main.c`.

Les 10 LEDs se commandent avec la fonction `IOWR_ALTERA_AVALON_PIO_DATA(base, data)` où `base = PIO_0_BASE` et `data` qui prend un entier qui vaut 2^w + 1, où `0 <= w < 10`.

La valeur `data` est un nombre décimal allant de 1 à 513, qui permet d'allumer chaque LED en fonction de la valeur de l'expression `2^w + 1`.

Voici une image des LEDs qui s'allument après avoir compilé : 

![alt text](hello_world.png)

> Note : Il faut faire un "Build Project" avant de "Run" le code. 


## Niveau à bulles 

Pour obtenir l'inclinaison à partir de l'accéléromètre, on utilise les valeurs de `g` sur les axes. Par projection puis par calcul, on obtient les formules suivantes :

`atan2(-x,sqrt(y*y+z*z))*180/3.14` pour l'inclinaison sur l'axe x (roll) et `atan2(y,z)*180/3.14` pour l'inclinaison sur l'axe y (pitch).

La bulle sera représentée par une led allumée : quand l'inclinaison atteint un certain seuil, la vitese est modifiée en conséquence : entre 5° et 20° d'inclinaison, la vitesse est de 1 ; entre 20° et 40°, la vitesse est de 2 et ainsi de suite. 
En dessous de 5°, la vitesse est nulle.

Le code en C comporte une fonction principale `bubulle` et des sous fonctions pour découpe de tache : Elle initialise la led de départ, puis récupère les valeurs de l'accélerometre pour calculer l'inclinaison et la vitesse. Elle allume ensuite les LEDs une à une en fonction de leur vitesse jsuqu'à arriver à la LED 9 ou à la LED 0, ou dans quel cas elle stagne jusqu'à ce que l'inclinaison s'inverse. 

## Écran magique (suite)

Cette partie n'a pas pu être traîtée. 


