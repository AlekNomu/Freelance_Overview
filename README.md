# Freelance Overview

**Freelance Overview** is a Windows desktop app for French freelancers working under the *auto-entrepreneur* / *micro-entrepreneur* status.
Log the days you worked each month, and the app takes care of the paperwork:

- a **ready-to-send invoice** in Word and PDF, built from your own template,
- an **Excel workbook** that tracks your revenue, social contributions (URSSAF), taxes and net income over the months, quarters and years.

![How Freelance Overview works](docs/images/workflow.svg)

---

## Table of contents

- [Features](#features)
- [A tour of the app](#a-tour-of-the-app)
- [The Excel management workbook](#the-excel-management-workbook)
- [Installation](#installation)
- [First-time setup](#first-time-setup)
- [Customising the invoice template](#customising-the-invoice-template)
- [Where your data is stored](#where-your-data-is-stored)
- [Building from source](#building-from-source)
- [Project structure](#project-structure)

---

## Features

|                            |                                                                                                                                                                       |
| -------------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Half-day time tracking** | Select the mornings and afternoons you worked, day by day, for any month.                                                                                             |
| **Automatic revenue**      | Revenue (*C.A.*) = days worked × your daily rate (*TJM*).                                                                                                             |
| **Invoice generation**     | Creates `Facture_<n°>.docx` and `Facture_<n°>.pdf` from a Word template, with or without VAT.                                                                         |
| **Invoice numbering**      | Name invoices by *month_year* or by an auto-incremented number.                                                                                                       |
| **Payment terms**          | Due date either "end of next month" or a custom date.                                                                                                                 |
| **Excel overview**         | One `Freelance_Overview.xlsx` file with a yearly overview and a detailed sheet per year: revenue, URSSAF, VAT, income tax, costs and net income by month and quarter. |
| **VAT threshold alert**    | Offers to switch on VAT handling when your yearly revenue goes over the VAT-exemption threshold (*franchise en base de TVA*).                                         |
| **Your own rates**         | Daily rate, URSSAF rate, *versement libératoire* rate, income-tax rate, monthly costs and revenue cap are all configurable.                                           |

---

## A tour of the app

![Main window of Freelance Overview](docs/images/main-window.svg)

The window has two panels.

### Left panel: *Rapport d'activités mensuel* (monthly activity report)

1. **Pick the period.** Choose the year (*Année*) and month (*Mois*). The table shows every day of that month.
2. **Select the days you worked.** Each day has a *Matin* (morning) and an *Après-midi* (afternoon) cell, and each cell counts as half a day.
   - *Sélect. jours* selects every working day (Monday to Friday) in one click.
   - *Désélect. tout* clears the selection.
   - Click a cell to select or unselect that half-day. A public holiday or a half day off is just one click.
3. **Set the payment terms and VAT.**
   - *Échéance facture*: choose *À la fin du mois prochain* (end of next month) or *Choix de la date* (pick a date) for the invoice due date.
   - Tick *TVA* if you charge VAT for this month.
4. **Save the month.**
   - *Ajouter mon activité* saves the month, using your current rates.
   - *Supprimer une activité* deletes the saved month.
   - *Ouvrir le fichier de gestion* creates or refreshes the Excel workbook and opens it.

### Right panel: *Facturation Word & PDF* (invoicing)

5. Pick the year and month of a saved activity, check the invoice number (*N° de facture*), then click **_Générer la facture_**.
   The app fills in the Word template, saves the `.docx` to your output folder, converts it to `.pdf`, and offers to open it.

### Menus

| Menu      | Entry                               | What it does                                                                                                        |
| --------- | ----------------------------------- | ------------------------------------------------------------------------------------------------------------------- |
| *Fichier* | *Sélectionner le dossier de sortie* | Choose the folder for invoices and the Excel workbook.                                                              |
| *Édition* | *Éditer mes informations*           | Set your daily rate, URSSAF rate, *versement libératoire* rate, income-tax rate, monthly costs and maximum revenue. |
| *Édition* | *Modifier le numéro de facture*     | Name invoices by *Mois_année* (e.g. `Facture_11_2026`) or by *Nombre* (e.g. `Facture_11`).                          |
| *Édition* | *Éditer mon taux d'imposition*      | Change the income-tax rate for every month of a given year.                                                         |
| *Aide*    | *How to use* / *About ...*          | Help and version information.                                                                                       |

---

## The Excel management workbook

*Ouvrir le fichier de gestion* creates `Freelance_Overview.xlsx` in your output folder. Each year gets two sheets:

- **`Overview <year>`**: every month's days worked, revenue, net income (with *versement libératoire* or with standard income tax) and invoice due date, plus a quarterly breakdown.
- **`<year>`**: the detailed figures for each month (revenue, URSSAF, VAT, income tax, costs, total charges and net income).

![Excel overview sheet](docs/images/excel-overview.svg)

---

## Installation

### Requirements

| Requirement                  | Why                                                                 |
| ---------------------------- | ------------------------------------------------------------------- |
| **Windows 10 / 11** (64-bit) | The app is built for Windows only.                                  |
| **Python 3** on your `PATH`  | Invoices are generated by a small Python script (`convertWord.py`). |
| **Microsoft Word**           | The `docx2pdf` library uses Word to convert invoices to PDF.        |

### Step 1: Install Python

1. Download Python 3 from [python.org](https://www.python.org/downloads/windows/).
2. In the installer, **tick "Add python.exe to PATH"** before you click *Install Now*.
3. Open a new terminal and check that it works:

   ```powershell
   python --version
   ```

### Step 2: Install Freelance Overview

1. Get the installer, **`Freelance_Overview_Setup.exe`**: download it from the repository's *Releases* page, or [build it yourself](#building-from-source).
2. Run it and follow the wizard (English or French). By default the app goes into `C:\Program Files\Freelance Overview`.
3. Optionally tick *Create a desktop shortcut*.

### Step 3: Install the Python libraries

The installer puts a helper script in the install folder. Double-click **`python-req.bat`** in `C:\Program Files\Freelance Overview`, or run this from that folder:

```powershell
pip install -r requirements.txt
```

This installs `python-docx`, `docx2pdf` and `python-dateutil`.

You're ready. Start **Freelance Overview** from the Start menu.

---

## First-time setup

1. **Choose an output folder.** Go to *Fichier → Sélectionner le dossier de sortie* and pick the folder for your invoices and the Excel workbook.
2. **Enter your details.** Go to *Édition → Éditer mes informations*:

   | Field                   | Meaning                               | Default |
   | ----------------------- | ------------------------------------- | ------- |
   | *TJM*                   | Daily rate (€)                        | 400     |
   | *URSAFF*                | Social contribution rate (%)          | 21.3    |
   | *Versement Libératoire* | Flat-rate income-tax option (%)       | 2.2     |
   | *Impôts*                | Standard income-tax rate (%)          | 19.5    |
   | *Frais*                 | Monthly costs (€)                     | 50      |
   | *Max C.A.*              | Yearly revenue cap for the status (€) | 77,700  |

   These are only defaults. Check the current rates for your own activity on [urssaf.fr](https://www.urssaf.fr/) and [impots.gouv.fr](https://www.impots.gouv.fr/).
   When you save a month, the rates in force at that moment are stored with it, so changing them later doesn't rewrite past months.

3. **Pick how invoices are named.** Go to *Édition → Modifier le numéro de facture*.

---

## Customising the invoice template

Invoices are built from two Word templates in the install folder:

- `billing_template.docx`: invoice without VAT,
- `billing_tva_template.docx`: invoice with VAT.

Edit them in Word to add your name, address, SIRET, bank details and so on. Then put these placeholders where you want the values to appear (in normal text or inside tables):

| Placeholder | Replaced with                  |
| ----------- | ------------------------------ |
| `VAR1`      | Invoice number / name          |
| `VAR2`      | Number of days worked          |
| `VAR3`      | Daily rate (TJM)               |
| `VAR4`      | Total excluding VAT            |
| `VAR5`      | Due date                       |
| `VAR6`      | VAT amount (20%)               |
| `VAR7`      | Total including VAT            |
| `VAR8`      | Date the invoice was generated |

> **Tip:** Word sometimes splits a word into several hidden "runs" (for example after spell-check or a formatting change). If a placeholder isn't replaced, delete it and type it again in one go.

---

## Building from source

### Prerequisites

- [Qt 6.5](https://www.qt.io/download-qt-installer) with the **MinGW 64-bit** kit and the **Qt SQL** module
- Qt Creator (installed with Qt)
- Optional: [Inno Setup 6](https://jrsoftware.org/isinfo.php) to build the installer

### Build

1. Clone the repository:

   ```bash
   git clone https://github.com/AlekNomu/helpAE.git
   ```

2. Open `helpAE/helpAE.pro` in Qt Creator.
3. Select the *Desktop Qt 6.5.x MinGW 64-bit* kit, choose the **Release** configuration and build.

### Package and build the installer

1. Collect the Qt runtime next to the executable:

   ```powershell
   windeployqt --release path\to\Freelance_Overview.exe
   ```

2. Copy these files from `helpAE/Externals/` into the same folder:
   `billing_template.docx`, `billing_tva_template.docx`, `convertWord.py`, `requirements.txt`, `python-req.bat`.
3. Open `helpAE/helpAE_app_setup.iss` in Inno Setup and change the `Source:` paths in the `[Files]` section to point at that folder.
4. Compile the script. The installer `Freelance_Overview_Setup.exe` is written to `helpAE/Output/`.
