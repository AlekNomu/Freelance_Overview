import sys
import docx
import os
from docx2pdf import convert
from datetime import datetime
from dateutil.relativedelta import relativedelta

def modify_docx(docx_path, keyword1, billing_name, keyword2, nbDaysWorked, keyword3, TJMprice, keyword4, totalPrice, keyword5, billTerm, keyword6, tvaPrice, keyword7, totalPriceTva, output_file_path):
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

        # Get the current date and new variable
        current_date = datetime.today().strftime('%d/%m/%Y')
        keyword8 = "VAR8"

        # Go to all the paragraph of the document
        for paragraph in doc.paragraphs:
            for run in paragraph.runs:
                # Search for the keyword and replace it
                if keyword1 in run.text:
                    run.text = run.text.replace(keyword1, billing_name)
                if keyword2 in run.text:
                    run.text = run.text.replace(keyword2, nbDaysWorked)
                if keyword3 in run.text:
                    run.text = run.text.replace(keyword3, TJMprice)
                if keyword4 in run.text:
                    run.text = run.text.replace(keyword4, totalPrice)
                if keyword5 in run.text:
                    run.text = run.text.replace(keyword5, billTerm)
                if keyword6 in run.text:
                    run.text = run.text.replace(keyword6, tvaPrice)
                if keyword7 in run.text:
                    run.text = run.text.replace(keyword7, totalPriceTva)
                if keyword8 in run.text:
                    run.text = run.text.replace(keyword8, current_date)

            # Go through all the tables of the document
            for table in doc.tables:
                # Go through all the rows of the table
                for row in table.rows:
                    # Go through all the cells of the row
                    for cell in row.cells:
                        # Search for the keywords and replace them
                        for paragraph in cell.paragraphs:
                            if keyword1 in paragraph.text:
                                paragraph.text = paragraph.text.replace(keyword1, billing_name)
                            if keyword2 in paragraph.text:
                                paragraph.text = paragraph.text.replace(keyword2, nbDaysWorked)
                            if keyword3 in paragraph.text:
                                paragraph.text = paragraph.text.replace(keyword3, TJMprice)
                            if keyword4 in paragraph.text:
                                paragraph.text = paragraph.text.replace(keyword4, totalPrice)
                            if keyword5 in paragraph.text:
                                paragraph.text = paragraph.text.replace(keyword5, billTerm)
                            if keyword6 in paragraph.text:
                                paragraph.text = paragraph.text.replace(keyword6, tvaPrice)
                            if keyword7 in paragraph.text:
                                paragraph.text = paragraph.text.replace(keyword7, totalPriceTva)
                            if keyword8 in paragraph.text:
                                paragraph.text = paragraph.text.replace(keyword8, current_date)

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
    if len(sys.argv) != 17:
        print("Usage: python script.py <docx_path> <keyword1> <billing_name> <keyword2> <nbDaysWorked> <keyword3> <TJMprice> <keyword4> <totalPrice> <keyword5> <billTerm> <keyword6> <tvaPrice> <keyword7> <totalPriceTva> <output_file_path>")
        sys.exit(1)
    docx_path = sys.argv[1]
    keyword1 = sys.argv[2]
    billing_name = sys.argv[3]
    keyword2 = sys.argv[4]
    nbDaysWorked = sys.argv[5]
    keyword3 = sys.argv[6]
    TJMprice = sys.argv[7]
    keyword4 = sys.argv[8]
    totalPrice = sys.argv[9]
    keyword5 = sys.argv[10]
    billTerm = sys.argv[11]
    keyword6 = sys.argv[12]
    tvaPrice = sys.argv[13]
    keyword7 = sys.argv[14]
    totalPriceTva = sys.argv[15]
    output_file_path = sys.argv[16]
    modify_docx(docx_path, keyword1, billing_name, keyword2, nbDaysWorked, keyword3, TJMprice, keyword4, totalPrice, keyword5, billTerm, keyword6, tvaPrice, keyword7, totalPriceTva, output_file_path)
