#!/bin/bash
# Pierpaolo Garofalo
# Dicembre 2026
# https://pier.unirc.eu
############################
function enterKey(){
    read -n1 -s -r -p $'Press space to continue...\n' key
}
############################
REMOTES=("github" "codeberg")
BRANCH="main"

# Controlla se ci sono modifiche (staged o unstaged)
if [[ -n $(git status --porcelain) ]]; then
	git status --porcelain
	enterKey
    echo "Modifiche rilevate, preparazione commit..."

    # Aggiunge nuovi file e rimuove quelli cancellati
    git add -A

    # Commit con messaggio automatico timestamp
    git commit -m "Aggiornamento: $(date '+%Y-%m-%d %H:%M:%S')"

    # Push su tutti i remoti
    for remote in "${REMOTES[@]}"; do
        echo "Pushing su $remote/$BRANCH..."
        git push "$remote" "$BRANCH"
    done

    echo "Push completati!"
else
    echo "Nessuna modifica da committare."
fi

