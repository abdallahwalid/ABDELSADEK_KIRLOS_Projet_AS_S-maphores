# Compte-Rendu — Projet Nanvix 2 : Sémaphores

## 1. Informations générales

**Étudiants :**

* ABDELSADEK Abdallah
* KIRLOS Youssef

**Sujet choisi :** Sémaphores



## 2. Présentation du projet

L’objectif de ce projet est d’implémenter le mécanisme de synchronisation des **sémaphores** dans le noyau du système d’exploitation Nanvix.

Les sémaphores permettent de coordonner l’accès à des ressources partagées entre plusieurs processus afin d’éviter les problèmes de concurrence (race conditions).

Un sémaphore est composé de :

* une **valeur entière**
* une **file d’attente de processus bloqués**

Les opérations principales sont :

* **down()** : décrémente la valeur ou bloque le processus
* **up()** : incrémente la valeur ou réveille un processus

---

## 3. Mise en œuvre

### 3.1 Implémentation dans le noyau

Nous avons implémenté les sémaphores dans le noyau de Nanvix en créant une structure :

```c
struct semaphore {
    unsigned key;
    int value;
    struct process *queue;
};
```

Une table de sémaphores est utilisée pour gérer plusieurs sémaphores simultanément.

---

### 3.2 Appels système

Nous avons ajouté trois appels système :

* **semget(key)**
  Permet de créer ou récupérer un sémaphore associé à une clé.

* **semctl(semid, cmd, val)**
  Permet de contrôler le sémaphore :

  * GETVAL : obtenir la valeur
  * SETVAL : modifier la valeur
  * IPC_RMID : supprimer le sémaphore

* **semop(semid, op)**
  Permet d’effectuer les opérations :

  * op < 0 → down()
  * op > 0 → up()

Ces appels système ont été ajoutés dans :

* `syscalls.c`
* `syscall.h`

---

### 3.3 Organisation des fichiers

Fichiers créés :

* `src/kernel/sys/sem.c`
* `src/kernel/sys/sem/semget.c`
* `src/kernel/sys/sem/semctl.c`
* `src/kernel/sys/sem/semop.c`
* `src/kernel/sys/sem/sem.h`

Fichiers modifiés :

* `src/kernel/sys/syscalls.c`
* `include/nanvix/syscall.h`

Programme utilisateur :

* `src/ubin/prodcons/prodcons.c`

---

## 4. Programme de test : Producteur / Consommateur

Nous avons implémenté un programme utilisateur mettant en œuvre le problème classique du **producteur-consommateur**.

### Fonctionnement :

* Le **producteur** produit des éléments
* Le **consommateur** consomme ces éléments
* Les sémaphores garantissent la synchronisation

### Résultat obtenu :

```text
Producer produced item
Consumer consumed item
Producer produced item
Consumer consumed item
...
```

Ce résultat montre que :

* les processus sont correctement synchronisés
* aucune condition de concurrence n’apparaît

---

## 5. Validation

Le bon fonctionnement du projet a été validé en :

* compilant Nanvix avec les modifications
* exécutant le système avec QEMU
* lançant le programme `prodcons`

Les résultats obtenus confirment que les sémaphores fonctionnent correctement.

---

## 6. Conclusion

Nous avons réussi à implémenter les sémaphores dans le noyau de Nanvix ainsi que les appels système associés.

Le programme producteur-consommateur démontre que la synchronisation entre processus est correctement assurée.

Ce projet nous a permis de mieux comprendre :

* la gestion des processus dans un noyau
* les mécanismes de synchronisation
* l’implémentation des appels système

---
