# **************************************************************************** #
#                                                                              #
#                                                          ::::::::            #
#    README.md                                           :+:    :+:            #
#                                                       +:+                    #
#    By: bmassot <marvin@42.fr>                        +#+                     #
#                                                     +#+                      #
#    Created: 2026/01/15 13:57:03 by bmassot        #+#    #+#                 #
#    Updated: 2026/01/15 13:57:05 by bmassot        ########   odam.nl         #
#                                                                              #
# **************************************************************************** #

# Minitalk

*Projet réalisé dans le cadre du cursus 42 par bmassot.*

## Description

Minitalk est un projet de communication inter-processus utilisant les signaux UNIX. Le but est de créer un système client-serveur où le client envoie un message au serveur en utilisant uniquement deux signaux : `SIGUSR1` et `SIGUSR2`.

## Comment ça marche ?

### Principe de base

Le message est transmis **bit par bit** :
- `SIGUSR1` = bit à 1
- `SIGUSR2` = bit à 0

Chaque caractère fait 8 bits, donc on envoie 8 signaux par caractère.

### Exemple concret

Pour envoyer le caractère 'A' (ASCII 65 = 0b01000001) :
```
Bit 7 → 0 → SIGUSR2
Bit 6 → 1 → SIGUSR1
Bit 5 → 0 → SIGUSR2
Bit 4 → 0 → SIGUSR2
Bit 3 → 0 → SIGUSR2
Bit 2 → 0 → SIGUSR2
Bit 1 → 0 → SIGUSR2
Bit 0 → 1 → SIGUSR1
```

## Compilation

Compiler avec :
```
make
```

Compiler avec bonus :
```
make bonus
```

## Utilisation

### Version obligatoire

Lancer le serveur :
```
./server
```

Le serveur affiche son PID, par exemple : `SERVER PROCESS ID | 12345`

Envoyer un message :
```
./client 12345 "Hello World!"
```

Le serveur affiche : `Hello World!`

### Version bonus

Lancer le serveur bonus :
```
./server_bonus
```

Envoyer un message avec ACK :
```
./client_bonus 12345 "Bonjour 42! 🚀"
```

Le client attend l'ACK et affiche : `Message reçu par le serveur! ✅`

## Différences Mandatory vs Bonus

### Mandatory (server.c / client.c)
- Communication unidirectionnelle
- Pas d'accusé de réception
- Support des caractères ASCII classiques

### Bonus (server_bonus.c / client_bonus.c)
- ✅ **ACK** : Le serveur envoie un signal au client quand le message est complet
- ✅ **Unicode** : Support des emojis et caractères spéciaux (UTF-8)
- Le client attend l'ACK avec `pause()` dans une boucle infinie

## Détails techniques

### Client

1. Convertit le PID en entier
2. Pour chaque caractère du message :
   - Envoie les 8 bits du MSB vers le LSB
   - Utilise `usleep(100)` entre chaque signal
3. Envoie un caractère `\0` pour marquer la fin

### Serveur

1. Affiche son PID au démarrage
2. Configure le handler pour `SIGUSR1` et `SIGUSR2`
3. Entre dans une boucle infinie avec `pause()`
4. À chaque signal :
   - Décale `c` à gauche
   - Ajoute le bit (1 ou 0)
   - Incrémente `bit`
   - Si 8 bits reçus → affiche le caractère et reset

### Serveur Bonus

Identique au serveur normal, mais :
- Utilise `sigaction` avec `SA_SIGINFO` pour récupérer le PID du client
- Quand il reçoit `\0`, il envoie `SIGUSR1` au client (ACK)

### Client Bonus

- Configure un handler pour recevoir `SIGUSR1` (ACK)
- Après l'envoi, attend dans une boucle `pause()`
- Quand l'ACK arrive → affiche message et exit


## Instructions

Tester avec des messages courts :
```
./client [PID] "Hello"
```

Tester avec des messages longs :
```
./client [PID] "Lorem ipsum dolor sit amet, consectetur adipiscing elit..."
```

Tester avec Unicode (bonus) :
```
./client_bonus [PID] "Hello 🌍 World 🚀"
```

Tester plusieurs clients en parallèle :
```
./client [PID] "Message 1" &
./client [PID] "Message 2" &
./client [PID] "Message 3"
```

## Ressources

- Documentation Linux sur les signaux (`man signal`, `man sigaction`)
- Wikipedia : Communication inter-processus
- Compréhension des opérations bit à bit

### Utilisation de l'IA

J'ai utilisé l'IA (GitHub Copilot) pour :
- Comprendre le fonctionnement des signaux UNIX
- Optimiser le timing avec `usleep`
- Formater ce README

## Nettoyage

```
make clean
make fclean
make re
```

