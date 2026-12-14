#!/bin/bash

toolbox=".sh-toolbox"
archives="$toolbox/archives"

if [ ! -d "$toolbox" ]
then 
	echo "erreur dossier inexistant"
	 exit 1
fi


if [ ! -f "$archives" ]
then
	echo "erreur fichier non existant"
	exit 2
fi

echo "liste de fichiers importées: "
while IFS=':' read -r nom date cle;
do
	if [[ "$nom" == [0-9]* ]]
	then
		continue
	fi

        if [ -z "$nom" ]
        then 
                continue 
        fi
	archivename="$nom"  
        if [ ! -e ".sh-toolbox/$archivename" ]
        then
                echo "$archivename listée mais absente dans du dossier " 
		continue
        fi
 
	if [ -n "$cle" ]
	then
		cle_connue="oui"
	else 
		cle_connue="non"
	fi
	echo "NOM: $nom, DATE: $date, Clé connue: $cle_connue"
done < "$archives"  
	

for file in .sh-toolbox/*.tar.gz
do 
	fichier=$(basename "$file")
	grep -q "$fichier" "$archives"
	if [ "$?" -ne 0 ]
	then 
		echo "avertissement: $fichier non listée "
		exit 3 
	fi 
done 
