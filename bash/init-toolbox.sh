#!/bin/bash


if [ ! -d ".sh-toolbox" ]
then
      echo "dossier inexistant "
      mkdir ".sh-toolbox"
      echo "dossier crée "

else
      echo "dossier déja existant"

fi

cd .sh-toolbox

if [ ! -f "archives" ]
then
      echo "fichier non existant"
      echo "0" > archives
      echo "fichier  archives crée et initialiser a 0"
else
      echo "fichier déja existant"

fi


if [ $(ls | wc -w) -ne 1 ]
then
    echo " le dossier contient d'autres fichiers ou sous-dossiers !"
    exit 2
else
    echo "il ne contient que archives"

fi 
exit 0
