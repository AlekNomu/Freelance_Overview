import sys
import docx
import os
from docx2pdf import convert

def modify_docx(docx_path, keyword1, replace_word1, keyword2, replace_word2, output_file_path):
    """
    Function to search and replace 2 keywords into a docx document.
    """
    try:
        # Verify if the 2 files exists, if yes, delete them
        if os.path.exists(output_file_path):
            os.remove(output_file_path)

        pdf_sortie = output_file_path.replace(".docx", ".pdf")
        if os.path.isfile(pdf_sortie):
            os.remove(pdf_sortie)

        # Load the docx file
        doc = docx.Document(docx_path)

        # Go to all the paragraph of the document
        for paragraph in doc.paragraphs:
            # Search for the keyword and replace it
            paragraph.text = paragraph.text.replace(keyword1, replace_word1)
            paragraph.text = paragraph.text.replace(keyword2, replace_word2)

        # Save the modified docx into the new path
        doc.save(output_file_path)

        # Convert the docx to pdf
        convert(output_file_path)
    except docx.exceptions.PackageNotFoundError as e:
        # The docx file can't be find
        print("Erreur : Le fichier Word n'a pas pu être ouvert. Vérifiez que le chemin est correct et que le fichier existe.")
        sys.exit(1)
    except Exception as e:
        # Manages the others errors
        print("Erreur lors de la modification du fichier Word :", e)
        sys.exit(1)

# Call the function with the necessary args
if __name__ == "__main__":
    if len(sys.argv) != 7:
        print("Usage: python script.py <docx_path> <keyword1> <replace_word1> <keyword2> <replace_word2> <output_file_path>")
        sys.exit(1)
    docx_path = sys.argv[1]
    keyword1 = sys.argv[2]
    replace_word1 = sys.argv[3]
    keyword2 = sys.argv[4]
    replace_word2 = sys.argv[5]
    output_file_path = sys.argv[6]
    modify_docx(docx_path, keyword1, replace_word1, keyword2, replace_word2, output_file_path)
