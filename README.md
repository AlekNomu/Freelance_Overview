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
- [Building from source](#building-from-source)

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

1. Get the installer, **`Freelance_Overview_Setup.exe`**: download it from the repository's [*Releases*](https://github.com/AlekNomu/Freelance_Overview/releases/latest) page, or [build it yourself](#building-from-source).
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
   | *Max C.A.*              | Yearly revenue cap for the status (€) | 83,600  |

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

The project builds with **CMake** and is set up for **Visual Studio Code**.

### Prerequisites

Install Qt and its tools with [aqtinstall](https://github.com/miurahr/aqtinstall) (no Qt account needed):

```powershell
pip install aqtinstall
aqt install-qt  windows desktop 6.8.3 win64_mingw -O C:\Qt
aqt install-tool windows desktop tools_mingw1310 qt.tools.win64_mingw1310 -O C:\Qt
aqt install-tool windows desktop tools_cmake qt.tools.cmake -O C:\Qt
aqt install-tool windows desktop tools_ninja qt.tools.ninja -O C:\Qt
```

This gives you Qt 6.8.3, the matching MinGW 13.1 compiler and debugger, CMake and Ninja, all under `C:\Qt`.
The Excel library [QXlsx](https://github.com/QtExcel/QXlsx) is bundled in `Freelance_Overview/third_party/qtxlsx`.

> Qt somewhere else? Create `Freelance_Overview/CMakeUserPresets.json` with presets that inherit from `debug` / `release` and override the `QT_DIR` and `QT_TOOLS_DIR` environment variables. The file is ignored by git.

### Build and run in VS Code

1. Clone the repository and open its root folder in VS Code:

   ```bash
   git clone https://github.com/AlekNomu/Freelance_Overview.git
   code Freelance_Overview
   ```

2. Install the recommended extensions when prompted: *C/C++*, *CMake Tools* and the *Qt Extension Pack*.
3. Pick the **Debug (Qt MinGW)** configure preset in the CMake Tools status bar.
4. Press **F7** to build and **F5** to run under the debugger.

The build goes to `build/<preset>/`. The Word templates and `convertWord.py` are copied next to the executable, so invoice generation also works from a development build.

### Build from the command line

```powershell
cd Freelance_Overview
C:\Qt\Tools\CMake_64\bin\cmake.exe --preset release
C:\Qt\Tools\CMake_64\bin\cmake.exe --build --preset release
```

### Running the tests

- **VS Code:** open the *Testing* panel: CMake Tools lists every test, and you can run or debug them from there.

### Package and build the installer

1. Create the deploy folder: the executable, the Qt runtime (via `windeployqt`) and the files from `Freelance_Overview/Externals/`:

   ```powershell
   C:\Qt\Tools\CMake_64\bin\cmake.exe --build --preset deploy
   ```

   The result is in `build/release/deploy/`.
2. Open `Freelance_Overview/Freelance_Overview_setup.iss` in [Inno Setup 6](https://jrsoftware.org/isinfo.php). Its `[Files]` section already points at `build/release/deploy/`.
3. Compile the script. The installer `Freelance_Overview_Setup.exe` is written to `Freelance_Overview/Output/`.

### Continuous integration and releases

GitHub Actions ([`.github/workflows/ci.yml`](.github/workflows/ci.yml)) builds the app and runs the unit tests on every push and pull request.
Pull requests and pushes to `main` also build the installer and a portable zip, available in the run's *Artifacts*.

Each push to `main` publishes a release `v<VERSION>` with `Freelance_Overview_Setup.exe` and `Freelance_Overview_portable.zip`, `VERSION` being the one in `project()` of `Freelance_Overview/CMakeLists.txt`.
Bump it before merging to `main`: if the release already exists, nothing new is published.
