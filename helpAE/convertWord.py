import sys
import docx

def modifier_fichier_word(chemin_fichier_word, mot_cle1, remplacement1, mot_cle2, remplacement2, chemin_sortie):
    """
    Fonction pour rechercher et remplacer deux mots clés dans un fichier Word.

    Args:
        chemin_fichier_word (str): Le chemin vers le fichier Word à modifier.
        mot_cle1 (str): Le premier mot clé à rechercher dans le fichier Word.
        remplacement1 (str): Le texte de remplacement pour le premier mot clé.
        mot_cle2 (str): Le deuxième mot clé à rechercher dans le fichier Word.
        remplacement2 (str): Le texte de remplacement pour le deuxième mot clé.
        chemin_sortie (str): Le chemin de sortie pour le nouveau fichier Word modifié.
    """
    try:
        # Charger le fichier Word
        doc = docx.Document(chemin_fichier_word)

        # Parcourir tous les paragraphes du document
        for paragraph in doc.paragraphs:
            # Rechercher le mot clé 1 et le remplacer
            if mot_cle1 in paragraph.text:
                paragraph.text = paragraph.text.replace(mot_cle1, remplacement1)

            # Rechercher le mot clé 2 et le remplacer
            if mot_cle2 in paragraph.text:
                paragraph.text = paragraph.text.replace(mot_cle2, remplacement2)

        # Enregistrer le fichier Word modifié
        doc.save(chemin_sortie)

        # Imprimer un message de succès
        print("Le fichier Word a été modifié avec succès.")
    except docx.exceptions.PackageNotFoundError as e:
        # Gérer l'erreur de fichier Word introuvable
        print("Erreur : Le fichier Word n'a pas pu être ouvert. Vérifiez que le chemin est correct et que le fichier existe.")
        sys.exit(1)
    except Exception as e:
        # Gérer les autres erreurs
        print("Erreur lors de la modification du fichier Word :", e)
        sys.exit(1)

# Appeler la fonction avec les arguments nécessaires
if __name__ == "__main__":
    if len(sys.argv) != 7:
        print("Usage: python script.py <chemin_fichier_word> <mot_cle1> <remplacement1> <mot_cle2> <remplacement2> <chemin_sortie>")
        sys.exit(1)
    chemin_fichier_word = sys.argv[1]
    mot_cle1 = sys.argv[2]
    remplacement1 = sys.argv[3]
    mot_cle2 = sys.argv[4]
    remplacement2 = sys.argv[5]
    chemin_sortie = sys.argv[6]
    modifier_fichier_word(chemin_fichier_word, mot_cle1, remplacement1, mot_cle2, remplacement2, chemin_sortie)
