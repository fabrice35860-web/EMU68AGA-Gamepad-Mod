# EMU68AGA Gamepad Mod · Raspberry Pi 3

Pilotez Workbench, lancez vos jeux et quittez WHDLoad depuis une manette Xbox 360 USB filaire. Le profil de démarrage permet de changer les boutons sans recompiler. Le stick droit déplace la souris Amiga et les gâchettes permettent de cliquer.

**[Télécharger la préversion v1.0.0-rc1](https://github.com/fabrice35860-web/EMU68AGA-Gamepad-Mod/releases/tag/v1.0.0-rc1)** · [Profil fourni](gamepad/gamepad.cfg) · [Crédits](GAMEPAD-MOD.md)

Variante indépendante de [FRF EMU68AGA Bare Metal v1.123-1P](https://github.com/futureretrofusion/EMU68AGA-Bare-Metal/tree/da54690365f6f6b07b88ae03a3e2a76ab8b60f31). Cible de développement Raspberry Pi 3 Model B v1.2 sous CaffeineOS Storm. Le remappage et la souris ont été testés sur Pi dans des prototypes antérieurs. Cette RC1 a été compilée et testée sur hôte. Le démarrage de cette version, GUIDE et la sortie des jeux restent à vérifier sur matériel. Aucun support Pi 4 revendiqué.

## Commandes

| Manette | Fonction du profil fourni |
|---|---|
| Stick gauche et croix | Directions du joystick |
| A, LB, RB | Fire |
| B, Y | Échap, Help |
| X, bouton Xbox (GUIDE) | F10, PrtSc (astérisque du pavé numérique Amiga) |
| START, BACK | Entrée, Espace |
| Stick droit | Souris à vitesse progressive, zone morte de 20 % |
| LT, RT | Clic gauche, clic droit |

## Installation sur une copie de la carte

1. Conservez votre carte fonctionnelle. Sauvegardez la partition FAT de la copie de test, notamment le noyau, config.txt et les profils. Utilisez une installation FRF Pi 3 déjà fonctionnelle avec votre propre système et vos ROM.
2. Téléchargez l’archive ZIP de démarrage et le fichier SHA256SUMS de la préversion. Vérifiez le ZIP avec `sha256sum -c SHA256SUMS` depuis le répertoire de téléchargement. Après extraction, vérifiez aussi les fichiers avec la même commande depuis le dossier extrait.
3. Sur la copie, mettez à l’abri le noyau précédent et le profil. Placez `kernel8.img` et `gamepad.cfg` à la racine de démarrage. Placez `overlays/frfpad5.dtbo` dans le répertoire des overlays utilisé par le firmware. Conservez les autres fichiers et partitions.
4. Adaptez la section Pi 3 active de `config.txt`. Conservez le mode 64 bits, les autres sections et les réglages existants. Évitez les doublons de profil ou de noyau.

```ini
[pi3]
kernel=kernel8.img
include gamepad.cfg
```

5. Éjectez proprement. Au démarrage, bougez le stick et cherchez `GAMEPAD MOD v1.0.0-rc1` et `MOUSE ON / X360 OK` sur le panneau étendu. Testez le pointeur, les clics et le débranchement pendant un appui avant de lancer un jeu.
6. Pour revenir en arrière, reprenez la carte fonctionnelle ou restaurez ensemble le noyau, config.txt et le profil sauvegardés.

## Personnalisation

Modifiez la ligne `dtoverlay=frfpad5,...` de gamepad.cfg et redémarrez. Conservez une ligne ASCII de moins de 98 caractères sans espaces. Le firmware interprète le fichier inclus comme du config.txt, utilisez une configuration de confiance.

Les boutons A, B, X, Y, LB, RB, START, BACK et GUIDE acceptent `FIRE`, `NONE`, `ESC`, `ENTER`, `HELP`, `SPACE`, `F1` à `F10`, `PrtSc` ou `*`. Une valeur absente ou inconnue restaure l’action d’origine. Pour A/B/X/Y/LB/RB, il s’agit de Fire. NONE désactive le bouton. Les touches communes restent actives jusqu’au dernier relâchement. Le profil frfpad5 intègre les réglages de souris. Pour inverser les clics, ajoutez juste après la ligne dtoverlay une ligne `dtparam=LT=MOUSE_RIGHT,RT=MOUSE_LEFT`. Cette surcharge dépend du firmware et reste à tester.

Sous WHDLoad, essayez X si le jeu utilise F10 et GUIDE pour PrtSc/*. L’option [QuitKey](https://www.whdload.de/docs/en/opt.html) dépend du Slave et de la configuration de WHDLoad.

## Compilation et tests

Depuis la racine du dépôt, sur Debian 13 x86-64, prévoir Git, Bash, Make, CMake 3.31, GCC hôte avec UBSan, gzip, xxd, dtc, les outils PowerPC GNU Linux GCC et G++ 14 avec binutils et la chaîne Arm GNU 15.2.Rel1 pour aarch64_be-none-linux-gnu. Les outils hôte et PowerPC doivent être dans PATH. Indiquez la racine extraite de la chaîne Arm.

```sh
export ARM_GNU_TOOLCHAIN=/chemin/vers/arm-gnu-toolchain-15.2.rel1-x86_64-aarch64_be-none-linux-gnu
bash verifier.sh
bash compiler.sh
```

Les résultats se trouvent dans `out/`. Le script compile la ROM PPC sans PIE et laisse le firmware existant en place. Le noyau encode des informations de compilation, dont la date. La chaîne amont recommandée est 15.3.rel2. Voir les [options amont](docs/BUILD_1.123-1P.md).

## Sources et licences

Les répertoires machine et tests proviennent de la révision FRF da54690 avec les adaptations de fabrice35860-web. Le dépôt inclut les sources du noyau et de l’overlay. Les composants conservent leurs licences respectives. Voir [licence du noyau](machine/LICENSE), [GPL v2](machine/COPYING), [MPL 2.0](machine/MPL-2.0.txt), [TinyUSB](machine/Emu68/third_party/tinyusb/LICENSE), [licence FRF](LICENSE-FRF.md), [mentions tierces](THIRD_PARTY_NOTICES.md) et [USB](USB-LICENSING.md).
