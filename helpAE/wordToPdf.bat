@echo off
echo Conversion de Word en PDF...

REM Chemin vers le fichier Word d'origine
set "fichier_word=C:\Chemin\vers\le\fichier.docx"

REM Chemin vers le fichier PDF de sortie
set "fichier_pdf=C:\Chemin\vers\le\fichier.pdf"

REM Chemin vers le programme Word
set "chemin_word=C:\Program Files\Microsoft Office\Office16\WINWORD.EXE"

REM Chemin vers le programme d'impression PDF
set "chemin_imprimante_pdf=C:\Program Files\Adobe\Acrobat DC\Acrobat\Acrobat.exe"

REM Ou utilisez le chemin vers CutePDF si vous utilisez CutePDF Writer
REM set "chemin_imprimante_pdf=C:\Program Files (x86)\Acro Software\CutePDF Writer\AcroRd32.exe"

REM Conversion du fichier Word en PDF
"%chemin_word%" "%fichier_word%" /q /n /mFilePrintDefault /mFilePrintPDF /mFileExit

echo Conversion terminée ! Le fichier PDF a été créé : "%fichier_pdf%"