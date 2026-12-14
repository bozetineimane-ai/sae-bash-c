#!/bin/bash 

archives=".sh-toolbox/archives"
if [ ! -d ".sh-toolbox" ]
then 
	echo "dossier inexistant "
	read -p "voulez vous créer le dossier (oui/non)" choix 
	if [ "$choix" == "oui" ]
	then 
		mkdir .sh-toolbox
	else 
		echo "le dossier est inexistant et n'a pas été créer"
	fi
fi

if [ ! -e ".sh-toolbox/archives" ]
then 
	echo "le fichier n'existe pas"
	read -p "voulez vous le créer (oui/non) " reponse
	if [ "$reponse" == "oui" ]
	then 
		touch .sh-toolbox/archives
	else
		echo " le fichier archives n existe pas et n a pas ete creer"
 	fi
fi

compteur=$(head -n 1 "$archives")
#pour éviter de traiter la premiere ligne le compteur 
tail -n +2 ".sh-toolbox/archives" | while IFS= read -r line 
do
	ligne=$(echo "$line" | tr -d ' \t\r')

	if [ -z "$ligne" ] 
	then
		continue
	fi
	nomarchive="${ligne%%:*}" 
	if [ ! -f ".sh-toolbox/$nomarchive" ]
	then
		read -p "voulez vous le supprimer (oui/non) :" rep
		if [ "$rep" == "oui" ]
		then 
			sed -i "\|^$nomarchive:|d" "$archives"
		fi
	fi
done


for fichier in .sh-toolbox/*.tar.gz
do
	if [ ! -f "$fichier" ]
	then
		continue
	fi 
	nomfichier=$(basename "$fichier")
	grep -q "^$nomfichier:" "$archives"
	if [ "$?" -ne 0 ]
	then
		read -p "voulez ajouter $nomfichier  au archives (oui/non)" rep
		if [ "$rep" == "oui" ]
		then
			#il faut mettre a jour le compteur 
			compteur=$(head -n 1 "$archives")
			incremente=$((compteur+1))
			sed -i "1s/.*/$incremente/" "$archives"
			echo "${nomfichier}:$(date +%Y%m%d-%H%M%S):" >> ".sh-toolbox/archives"
			echo "$nomfichier est bien ajoutée a archives"
		else
			echo " $nomfichier n'est pas ajoutée "
		fi
	fi
done 
exit 0
