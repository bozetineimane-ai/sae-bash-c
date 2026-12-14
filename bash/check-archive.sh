#!/bin/bash

tool_box=".sh-toolbox"
archives_file="$tool_box/archives"

if [ ! -d "$tool_box" ]
then
	echo "dossier inexistant"
	exit 1
fi

if [ ! -f "$archives_file" ]
then 
	echo "le fichier archives est inexistant"
	exit 2
fi 

# il faut lire le fichier lister toute les archives 


archives=()
indice=1

while IFS= read -r line; do 
# ignorer les lignes vides
	[ -z "$line" ] && continue 

# recup le nom de l'archive 
	archive_name="${line%%:*}"
	archives+=("$archive_name")
	echo "$indice  $archive_name"
	indice=$((indice + 1))
done < <(tail -n +2 "$archives_file")

if [ "${#archives[@]}" -eq 0 ]
then 
	echo "aucune archive n'est enregistrée dans le fichier"
	exit 5
fi 

# demander a l'utilisateur de choisir une archive 
echo 
read -p "choisissez une archive (1-${#archives[@]}) : " choix 

# vérification si le choix est valide 
if [ "$choix" -lt 1 ] || [ "$choix" -gt "${#archives[@]}" ]
then
	echo "choix invalide "
	exit 1
fi 

votrechoix="${archives[$((choix-1))]}"
echo " vous avez choisi l'archive : $votrechoix"

tempdir="temp-archive"
mkdir -p "$tempdir"
tar -xzf ".sh-toolbox/$votrechoix" -C "$tempdir"
if [ "$?" -ne 0 ]
then 
	echo "décompression échouée"
	exit 3
else
	echo "décompression ok "
fi 


logfile="$tempdir/var/log/auth.log"
if [ ! -f "$logfile" ]
then 
	echo " fichier introuvable "
	exit 4 
fi 

dernierAdmin=$(grep "admin" "$logfile" | tail -n 1)


if [ -z "$dernierAdmin" ]
then 
	echo "aucune connexion trouvée " 
	exit 4 
fi 

mois=$(echo "$dernierAdmin" | cut -d ' ' -f1)
jour=$(echo "$dernierAdmin" | cut -d ' ' -f2)
heure=$(echo "$dernierAdmin" | cut -d ' ' -f3)

dateadmin="$mois $jour $heure"
timestamp_admin=$(date -d "$dateadmin" +%s)
echo "ligne trouvée pour admin : $dernierAdmin"
echo "dernière connexion admin :$mois $jour $heure "
echo " timestamp admin: $timestamp_admin"

echo "fichier modifiés après la connexion"
listemodifie="listemodifie.txt"
> "$listemodifie"
for fichier in $(find "$tempdir" -type f )
do 
	modif=$(stat -c %Y "$fichier")
	if [ "$modif" -gt "$timestamp_admin" ]
	then
		echo "$fichier modifié après l'attaque "
		echo "$fichier" >> "$listemodifie" 
	
	fi 
done 

if [ ! -s "$listemodifie" ]
then
	echo "aucun fichier modifier apres la connexion "
fi 

#bonus 
echo "fichier non modifiés mais similaire "
while IFS= read -r modifie
do 
	nom_modif=$(basename "$modifie")
	taille_modif=$(stat -c %s "$modifie")
	for fichier in $(find "$tempdir" -type f )
	do 
		nom=$(basename "$fichier")
		taille=$(stat -c %s "$fichier")
		if [ "$nom" = "$nom_modif" ] && [ "$taille" -eq "$taille_modif" ]
		then	
			if ! grep -qx "$fichier" "$listemodifie"
			then 
				echo " similaire non modifié : $fichier "
			fi
		fi 
	done 
done < "$listemodifie"

exit 0  
