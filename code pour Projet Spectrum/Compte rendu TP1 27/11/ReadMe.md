  # Projet Spectrum
Rôles équipe : 
-  Acquisition, Affichage : Théo
-  Traitement : Rayan
-  Intégrateur : Nikita
  
Difficultés :
- Comprendre le cablage (entrée/sortie)
- Arriver a avancer à la même vitesse
- Manipulation git (televersement, importation)
  
Solutions apportées :
- Aide entre nous
- Investissement plus dans le montage
- Communication nette

* **SpectrumStart.ino (rôle d'intégrateur - fichier maître)**  
  Définit les paramètres globaux FHT (`FHT_SAMPLES_N = 256`, `OCT_NORM = 1`), connecte les bibliothèques (`AvrFHT`, `LiquidCrystal`) et annonce l'interface du module (`NB_OCTAVES`, `octaveForte`, `levelOctave`). Contrôle l'initialisation (`setup()`), la boucle principale (`loop()`) et le choix du mode de fonctionnement via la macro `TEST` (0 - mode normal, 1-4 - tests unitaires).

* **acquisition.ino (rôle de collecte de données)**  
  Contrôle la capture du signal audio du microphone MAX9814 sur la broche analogique `A1`. `initAcquisition()` définit la tension de référence externe `AREF` (3,3V), et `acquerir()` prend 256 échantillons, calcule la composante constante (`micMoy`) et centre le signal autour de zéro dans `fht_input[]`. Contient `testAcquisition()` (`TEST 1`) pour sortir la forme d'onde vers le traceur sur le port série.

* **treatment.ino (rôle de traitement)**  
  Effectue l'analyse de la fréquence du signal audio. La fonction `computeSpectrum()` lance la transformation rapide de Hartley (FHT) et distribue l'énergie audio à 7 octaves (`fht_oct_out[1..7]`). `analysis()` scanne les octaves, classe l'octave dominante (`octaveForte`, 1 à 7) et extrait son intensité (`levelOctave`, 0 à 255). Inclut `testProcess()` (`TEST 2`) et `testProcessTracer()` (`TEST 4`).

* **view.ino (Afficher le rôle)**  
  Contrôle l'affichage LCD1602 en mode 4 bits (broches `D2`-`D7`). `initDisplay()` initialise l'écran 16x2 et affiche l'en-tête du niveau d'octave sur la première ligne. `display()` efface les chiffres résiduels et met à jour le rang d'octave et le niveau de volume maximum sur la deuxième ligne. Contient `testDisplay()` (`TEST 3`) pour tester l'affichage sur des valeurs simulées.
<img width="2862" height="1598" alt="image" src="https://github.com/user-attachments/assets/2d88cf21-7699-4f72-b215-61307cbaf23d" />
<img width="2880" height="1676" alt="image" src="https://github.com/user-attachments/assets/fb9fbe0b-47f1-4b29-9ec6-7701d5a1685d" />
<img width="1570" height="984" alt="image" src="https://github.com/user-attachments/assets/4463c13b-fda1-4b08-b4ae-4b8b26545a79" />

_Mesures_ :

La durée mesurée pour les 256 conversions est de 28 676 µs

La fréquence d'échantillonnage est :

fe = 256 / 0.028676 = 8 927.33 Hz

La résolution fréquentielle est :

delta f = fe / 256 = 34.87 Hz

La fréquence de Nyquist est :

fN = fe / 2 = 4 463.67 Hz

_Bandes Octaves_ :
      - Octave 1 : 17.4 Hz - 52.3 Hz
      - Octave 2 : 52.3 Hz - 122.1 Hz
      - Octave 3 : 122.1 Hz - 261.5 Hz
      - Octave 4 : 261.5 - 540.6 Hz Hz
      - Octave 5 : 540.6 Hz - 1 098.6 Hz
      - Octave 6 : 1 098.6 Hz - 2 214.7 Hz
      - Octave 7 : 2 214.7 Hz - 4 446.8 Hz
      
_Prévision des sons purs_ :

- 440 Hz : octave 4
- 1 000 Hz : octave 5
- 2 000 Hz : octave 6
- 6 000 Hz : octave 7 après repliement spectral

_Son de 6 kHz_ :

La fréquence de 6 000 Hz > fréquence de Nyquist de 4 463.67 Hz

Il se produit donc un repliement spectral (aliasing) 

_La fréquence apparente mesurée est_ :

8 927.33 - 6 000 = 2 927.33 Hz

Cette fréquence appartient à l'octave 7

Donc l'octave 7 monte lors de l'émission d'un son pur de 6 kHz

_Séance finale_ : 

Notre visualiseur s'adresse aux chanteurs et rappeurs qui s'enregistrent chez eux. En affichant l'énergie du son sur 7 octaves, il les aide à voir si leur voix est plutôt grave ou aiguë, et à repérer un bruit de fond gênant avant une prise.
Ce visualiseur donne une indication, pas une mesure précise, il ne remplace ni un accordeur ni un sonomètre. Le gain automatique du micro atténue les différences de volume, et les bandes d'une octave sont trop larges pour identifier une note.


## Perspectives et pistes d'amélioration

Pour rapprocher le comportement du visualiseur de la perception auditive humaine sans surcharger le microcontrôleur Arduino Uno  deux optimisations logicielles pourraient être ajoutées :

- **Pondération fréquentielle de type A (courbe dBA) par tableau statique :**
   L'oreille humaine étant naturellement moins sensible aux basses fréquences qu'aux médiums de la voix (1 à 4 kHz), le spectre brut actuel tend à surestimer visuellement l'importance des graves par rapport au ressenti réel. L'application d'une pondération A consiste à corriger le niveau de chaque octave à l'aide d'un simple tableau de 7 coefficients fixes en dB (atténuation des octaves basses, valorisation des médiums), évitant tout calcul analytique coûteux en temps réel.

- **Conversion logarithmique par table de correspondance (*Look-Up Table*) :**
   Afin de convertir rapidement les grandeurs linéaires (amplitude efficace RMS ou sortie spectrale) en une échelle logarithmique en décibels sans ralentir la cadence d'échantillonnage ($f_e$) ni le rafraîchissement de l'écran LCD, les valeurs de logarithmes peuvent être précalculées et stockées dans une table en mémoire Flash. La conversion se résume alors à une simple lecture d'index en temps constant.

- **Double mode d'analyse pour le home-studio :**
   L'association de ces deux tables permettrait de proposer deux modes complémentaires : un mode **brut (linéaire/non pondéré)** pour diagnostiquer l'acoustique de la pièce et repérer les bruits parasites graves avant l'enregistrement, et un mode **pondéré A** pour visualiser la balance tonale de la voix telle qu'elle est perçue à l'écoute.
