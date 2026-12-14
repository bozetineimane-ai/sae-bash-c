#!/bin/bash


#bonus 
if [[ "$1" == "-f" || "$#" -gt 1 ]]
then 
	dossierArchives="archives"
	mkdir -p  "$dossierArchives"

	force=0
	if [ "$1" == "-f" ]
	then
		force=1
		shift  # on retire -f des argument 
	fi 

	if [ "$#" -lt 1 ]
	then 
		echo "entrez au moins une archive"
		exit 1
	fi 

	#boucle pour toute archive passer en param

	for archive in "$@"; do
		if [ ! -f "$archive" ]
		then
			echo "le fichier $archive n'existe pas "
			continue
		fi 
		nomarchive=$(basename "$archive")
		destination="$dossierArchives/$nomarchive"

		if [ -f "$destination" ] && [ "$force" -eq 0 ]
		then
			echo "archive déja existante,mettez -f pour forcer l'import"
 			continue
		fi

		cp "$archive" "$destination"

		if [ "$?" -eq 0 ]
		then
			if [ "$force" -eq 1 ]
			then
				echo "importation forcé réussi"
			else
				echo " archive importée "
			fi
		else
			echo " erreur lors de la copie "
		fi 
	done 

	exit 0
fi

if [ $# -eq 0 ]
then
    	echo "entrez des arguments "
	exit 1
fi

archive_path="$1"
archive_name=$(basename "$archive_path")
toolbox=".sh-toolbox"
archives_file="$toolbox/archives"

if [ ! -d "$toolbox" ]
then  
    echo "dossier inexistant"
    exit 1
fi

if [ ! -f "$archives_file" ]
then 
	echo "le fichier est manquant "
exit 4
fi

if [ ! -f "$archive_path" ]
then 
	echo "l'archive n'existe pas "
	exit 2
fi 

if [ -f "$toolbox/$archive_name" ]
then
        echo "fichier déja existant dans toolbox "
	echo "voulez vous l'écraser ? (oui/non)"
	read reponse 
	if [ "$reponse" = "oui" ]
	then
		cp "$archive_path" "$toolbox/$archive_name"
		courant=$(head -n 1 .sh-toolbox/archives)
       		increment=$((courant+1))
       		tmp=".sh-toolbox/archives.tmp"
		echo "$increment" > "$tmp"
        	tail -n +2 .sh-toolbox/archives >> $tmp
        	echo "$archive_name:$(date +%Y%m%d-%H%M%S):" >> $tmp
        	mv $tmp .sh-toolbox/archives
 
		if [ $? -eq 0 ]
		then
			echo "fichier remplacée avec succés."
			
		else 
			echo "erreur lors de la copie "
			exit 3
 		fi
	else 
		echo " copie annuléé"
		exit 0
	fi
else 
	cp "$archive_path" "$toolbox/$archive_name"
	courant=$(head -n 1 .sh-toolbox/archives)
	increment=$((courant+1))
	tmp=".sh-toolbox/archives.tmp"
	tail -n +2 .sh-toolbox/archives >> $tmp
	echo "$archive_name:$(date +%Y%m%d-%H%M%S):" >> $tmp
	mv $tmp .sh-toolbox/archives
	exit 0
fi

