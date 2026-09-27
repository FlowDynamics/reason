import os
import sys
from docx import Document
from docx.shared import Inches, Pt, RGBColor
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.enum.table import WD_TABLE_ALIGNMENT, WD_ALIGN_VERTICAL
from docx.oxml import OxmlElement, parse_xml
from docx.oxml.ns import nsdecls, qn

def set_cell_background(cell, fill_hex):
    shading_elm = parse_xml(f'<w:shd {nsdecls("w")} w:fill="{fill_hex}"/>')
    cell._tc.get_or_add_tcPr().append(shading_elm)

def set_cell_margins(cell, top=100, bottom=100, left=150, right=150):
    tcPr = cell._tc.get_or_add_tcPr()
    tcMar = OxmlElement('w:tcMar')
    for m, val in [('top', top), ('bottom', bottom), ('left', left), ('right', right)]:
        node = OxmlElement(f'w:{m}')
        node.set(qn('w:w'), str(val))
        node.set(qn('w:type'), 'dxa')
        tcMar.append(node)
    tcPr.append(tcMar)

def add_callout(doc, text, title="Hinweis:", bg_hex="EBF5FB", border_color="2980B9"):
    table = doc.add_table(rows=1, cols=1)
    table.alignment = WD_TABLE_ALIGNMENT.CENTER
    table.autofit = False
    
    cell = table.cell(0, 0)
    cell.width = Inches(6.2)
    set_cell_background(cell, bg_hex)
    set_cell_margins(cell, top=140, bottom=140, left=200, right=180)
    
    # Left border only
    tcPr = cell._tc.get_or_add_tcPr()
    borders = parse_xml(
        f'<w:tcBorders {nsdecls("w")}>\n'
        f'  <w:left w:val="single" w:sz="24" w:space="0" w:color="{border_color}"/>\n'
        f'  <w:top w:val="none"/>\n'
        f'  <w:right w:val="none"/>\n'
        f'  <w:bottom w:val="none"/>\n'
        f'</w:tcBorders>'
    )
    tcPr.append(borders)
    
    p = cell.paragraphs[0]
    p.paragraph_format.space_before = Pt(2)
    p.paragraph_format.space_after = Pt(2)
    run_t = p.add_run(f"{title} ")
    run_t.bold = True
    run_t.font.name = "Calibri"
    run_t.font.size = Pt(10)
    run_t.font.color.rgb = RGBColor(0x1B, 0x4F, 0x72)
    
    run_b = p.add_run(text)
    run_b.font.name = "Calibri"
    run_b.font.size = Pt(9.5)
    run_b.font.color.rgb = RGBColor(0x2C, 0x3E, 0x50)
    
    # Add spacing after callout
    p_after = doc.add_paragraph()
    p_after.paragraph_format.space_before = Pt(0)
    p_after.paragraph_format.space_after = Pt(6)

def add_figure(doc, img_path, caption, width_inch=5.8):
    if os.path.exists(img_path):
        p_img = doc.add_paragraph()
        p_img.alignment = WD_ALIGN_PARAGRAPH.CENTER
        p_img.paragraph_format.space_before = Pt(8)
        p_img.paragraph_format.space_after = Pt(3)
        run_img = p_img.add_run()
        run_img.add_picture(img_path, width=Inches(width_inch))
        
        p_cap = doc.add_paragraph()
        p_cap.alignment = WD_ALIGN_PARAGRAPH.CENTER
        p_cap.paragraph_format.space_before = Pt(2)
        p_cap.paragraph_format.space_after = Pt(12)
        run_cap = p_cap.add_run(caption)
        run_cap.font.name = "Calibri"
        run_cap.font.size = Pt(9)
        run_cap.italic = True
        run_cap.font.color.rgb = RGBColor(0x56, 0x65, 0x73)
    else:
        p_warn = doc.add_paragraph(f"[Bilddatei nicht gefunden: {img_path}]")
        p_warn.italic = True

def format_heading_1(p):
    p.paragraph_format.space_before = Pt(16)
    p.paragraph_format.space_after = Pt(6)
    p.paragraph_format.keep_with_next = True
    for r in p.runs:
        r.font.name = "Calibri"
        r.font.size = Pt(17)
        r.bold = True
        r.font.color.rgb = RGBColor(0x00, 0x33, 0x66)

def format_heading_2(p):
    p.paragraph_format.space_before = Pt(12)
    p.paragraph_format.space_after = Pt(4)
    p.paragraph_format.keep_with_next = True
    for r in p.runs:
        r.font.name = "Calibri"
        r.font.size = Pt(13.5)
        r.bold = True
        r.font.color.rgb = RGBColor(0x1A, 0x52, 0x76)

def format_heading_3(p):
    p.paragraph_format.space_before = Pt(8)
    p.paragraph_format.space_after = Pt(2)
    p.paragraph_format.keep_with_next = True
    for r in p.runs:
        r.font.name = "Calibri"
        r.font.size = Pt(11)
        r.bold = True
        r.font.color.rgb = RGBColor(0x28, 0x74, 0xA6)

def add_body_p(doc, text, bold_prefix="", space_after=6):
    p = doc.add_paragraph()
    p.paragraph_format.space_before = Pt(0)
    p.paragraph_format.space_after = Pt(space_after)
    p.paragraph_format.line_spacing = 1.15
    if bold_prefix:
        r_pre = p.add_run(bold_prefix)
        r_pre.bold = True
        r_pre.font.name = "Calibri"
        r_pre.font.size = Pt(10.5)
        r_pre.font.color.rgb = RGBColor(0x1B, 0x4F, 0x72)
    r_body = p.add_run(text)
    r_body.font.name = "Calibri"
    r_body.font.size = Pt(10)
    r_body.font.color.rgb = RGBColor(0x2C, 0x3E, 0x50)
    return p

def add_bullet_p(doc, text, bold_prefix=""):
    p = doc.add_paragraph(style='List Bullet')
    p.paragraph_format.space_before = Pt(1)
    p.paragraph_format.space_after = Pt(3)
    p.paragraph_format.line_spacing = 1.1
    if bold_prefix:
        r_pre = p.add_run(bold_prefix)
        r_pre.bold = True
        r_pre.font.name = "Calibri"
        r_pre.font.size = Pt(10)
        r_pre.font.color.rgb = RGBColor(0x1B, 0x4F, 0x72)
    r_body = p.add_run(text)
    r_body.font.name = "Calibri"
    r_body.font.size = Pt(10)
    r_body.font.color.rgb = RGBColor(0x2C, 0x3E, 0x50)
    return p

def style_table(table, col_widths, headers, data):
    table.alignment = WD_TABLE_ALIGNMENT.CENTER
    table.autofit = False
    
    # Header Row
    hdr_row = table.rows[0]
    for idx, heading in enumerate(headers):
        cell = hdr_row.cells[idx]
        cell.width = Inches(col_widths[idx])
        set_cell_background(cell, "003366")
        set_cell_margins(cell, top=100, bottom=100, left=120, right=120)
        p = cell.paragraphs[0]
        p.alignment = WD_ALIGN_PARAGRAPH.LEFT
        p.paragraph_format.space_before = Pt(2)
        p.paragraph_format.space_after = Pt(2)
        r = p.add_run(heading)
        r.bold = True
        r.font.name = "Calibri"
        r.font.size = Pt(9.5)
        r.font.color.rgb = RGBColor(0xFF, 0xFF, 0xFF)
        
    # Data Rows
    for r_idx, row_data in enumerate(data):
        row = table.add_row()
        bg_hex = "F8F9F9" if (r_idx % 2 == 1) else "FFFFFF"
        for c_idx, val in enumerate(row_data):
            cell = row.cells[c_idx]
            cell.width = Inches(col_widths[c_idx])
            set_cell_background(cell, bg_hex)
            set_cell_margins(cell, top=80, bottom=80, left=120, right=120)
            p = cell.paragraphs[0]
            p.alignment = WD_ALIGN_PARAGRAPH.LEFT
            p.paragraph_format.space_before = Pt(1)
            p.paragraph_format.space_after = Pt(1)
            r = p.add_run(val)
            r.font.name = "Calibri"
            r.font.size = Pt(9)
            r.font.color.rgb = RGBColor(0x2C, 0x3E, 0x50)

def main():
    doc = Document()
    
    # Page setup - Margins 2.0 cm (~0.787 in)
    sections = doc.sections
    for section in sections:
        section.top_margin = Inches(0.8)
        section.bottom_margin = Inches(0.8)
        section.left_margin = Inches(0.8)
        section.right_margin = Inches(0.8)
        
        # Header / Footer
        header = section.header
        p_hdr = header.paragraphs[0]
        p_hdr.alignment = WD_ALIGN_PARAGRAPH.RIGHT
        r_hdr = p_hdr.add_run("Reason v0.82 (Qt 6 Edition) – Benutzerhandbuch & Referenz")
        r_hdr.font.name = "Calibri"
        r_hdr.font.size = Pt(8.5)
        r_hdr.font.color.rgb = RGBColor(0x88, 0x88, 0x88)
        
        footer = section.footer
        p_ftr = footer.paragraphs[0]
        p_ftr.alignment = WD_ALIGN_PARAGRAPH.JUSTIFY
        r_ftr_l = p_ftr.add_run("Copyright bei frank.rueckert@htwsaar.de")
        r_ftr_l.font.name = "Calibri"
        r_ftr_l.font.size = Pt(8.5)
        r_ftr_l.font.color.rgb = RGBColor(0x88, 0x88, 0x88)

    base_dir = os.path.dirname(os.path.abspath(__file__))
    shots_dir = os.path.join(base_dir, "Screenshoots")

    # -------------------------------------------------------------------------
    # DECKBLATT / TITEL
    # -------------------------------------------------------------------------
    p_pre = doc.add_paragraph()
    p_pre.paragraph_format.space_before = Pt(30)
    p_pre.paragraph_format.space_after = Pt(6)
    r_sub0 = p_pre.add_run("FLOWDYNAMICS / HTW SAAR")
    r_sub0.font.name = "Calibri"
    r_sub0.font.size = Pt(12)
    r_sub0.bold = True
    r_sub0.font.color.rgb = RGBColor(0x29, 0x80, 0xB9)

    p_title = doc.add_paragraph()
    p_title.paragraph_format.space_before = Pt(0)
    p_title.paragraph_format.space_after = Pt(6)
    r_title = p_title.add_run("Reason")
    r_title.font.name = "Calibri"
    r_title.font.size = Pt(36)
    r_title.bold = True
    r_title.font.color.rgb = RGBColor(0x00, 0x33, 0x66)

    p_sub = doc.add_paragraph()
    p_sub.paragraph_format.space_before = Pt(0)
    p_sub.paragraph_format.space_after = Pt(18)
    r_sub = p_sub.add_run("Multidimensionale Versuchsdatenanalyse, DoE, Ersatzmodellierung & Optimierung\nVersion 0.82 (Qt 6 64-Bit Edition)")
    r_sub.font.name = "Calibri"
    r_sub.font.size = Pt(15)
    r_sub.font.color.rgb = RGBColor(0x1B, 0x4F, 0x72)

    add_callout(
        doc,
        "Offizielles Benutzerhandbuch und technische Dokumentation für die auf Qt Creator 16 (Enterprise) und "
        "Qt 6.9 portierte Version des Programms Reason. Enthält Schritt-für-Schritt-Anleitungen zu allen Modulen, "
        "den mathematischen Hintergründen (Inversdistanz-Methode, LOOCV), der 3D-OpenGL-Visualisierung und "
        "konkreten Beispielauswertungen anhand industrieller Messdaten.",
        title="Dokumenten-Übersicht:",
        bg_hex="F2F4F4",
        border_color="003366"
    )

    # Info-Block
    t_info = doc.add_table(rows=1, cols=2)
    style_table(
        t_info,
        [2.2, 4.0],
        ["Eigenschaft", "Details"],
        [
            ["Software", "Reason v0.82.0 (Qt 6 Edition)"],
            ["Entwickler / Copyright", "Prof. Dr.-Ing. Frank Rückert (frank.rueckert@htwsaar.de)"],
            ["Institution / Team", "htw saar / FlowDynamics"],
            ["Technologie-Stack", "C++17, Qt 6.9.0 (Widgets, Charts, OpenGL), MinGW 13.1 64-Bit, CMake / Ninja"],
            ["Plattform", "Windows 10 / Windows 11 (64-Bit)"],
            ["Beispieldatensätze", "Sacklochopt_100mu_DSA06_latinhypercube.rsn, Einmessung-Windokan 1Section1Ebene.txt"],
            ["Stand", "September 2026"]
        ]
    )

    doc.add_page_break()

    # -------------------------------------------------------------------------
    # INHALTSVERZEICHNIS (Textuell formatiert)
    # -------------------------------------------------------------------------
    p_toc_title = doc.add_paragraph("Inhaltsverzeichnis")
    format_heading_1(p_toc_title)

    toc_items = [
        ("1. Einführung & Anwendungsbereiche", "3"),
        ("2. Installation, Systemanforderungen & Schnellstart", "4"),
        ("3. Datenformate (.rsn, .txt, .csv) & Dynamische GUI-Erzeugung", "5"),
        ("4. Aufbau der Benutzeroberfläche & Menü-Referenz", "6"),
        ("5. Die Analyse- und Visualisierungs-Module", "8"),
        ("   5.1 Anthill Plot (Punkthaufen & Korrelationsanalyse)", "8"),
        ("   5.2 Distribution (Häufigkeitsverteilung & Grenzwerte)", "9"),
        ("   5.3 Parameter Variation (2D- & 3D-OpenGL-Ersatzmodell)", "10"),
        ("   5.4 Optimisation (Interaktives Multi-Parameter-Equalizer Dashboard)", "12"),
        ("   5.5 Sensitivity (Einflussanalyse & Min/Max-Kennzahlen)", "14"),
        ("   5.6 Validation & Leave-One-Out Cross-Validation (LOOCV)", "15"),
        ("   5.7 Rate Shaping (Profilanalyse)", "15"),
        ("6. Mathematische Grundlagen & Algorithmen", "16"),
        ("7. Entwickleranleitung: Kompilieren im Qt Creator 16", "17"),
        ("8. Kontakt & Support", "18"),
    ]

    for item, page in toc_items:
        p_t = doc.add_paragraph()
        p_t.paragraph_format.space_before = Pt(1)
        p_t.paragraph_format.space_after = Pt(2)
        r_item = p_t.add_run(item)
        r_item.font.name = "Calibri"
        r_item.font.size = Pt(10)
        if not item.startswith("   "):
            r_item.bold = True
            r_item.font.color.rgb = RGBColor(0x00, 0x33, 0x66)
        else:
            r_item.font.color.rgb = RGBColor(0x2C, 0x3E, 0x50)

    doc.add_page_break()

    # -------------------------------------------------------------------------
    # KAPITEL 1: EINFÜHRUNG
    # -------------------------------------------------------------------------
    p1 = doc.add_paragraph("1. Einführung & Anwendungsbereiche")
    format_heading_1(p1)

    add_body_p(
        doc,
        "Reason ist eine hochspezialisierte Ingenieur-Software zur multidimensionalen Datenanalyse, "
        "Surrogate-Modellierung (Ersatzmodellierung) und Auslegung komplexer physikalischer Systeme. "
        "Ursprünglich entwickelt für die transiente Simulation und Optimierung von Einspritzsystemen, hydraulischen "
        "Komponenten und Verbrennungsprozessen (Sacklochdüsen, Druckwellenphänomene, Rate Shaping), bietet Reason "
        "leistungsfähige mathematische Werkzeuge zur Reduktion von hochdimensionalen Versuchsräumen auf interaktiv "
        "erkundbare Modelle."
    )

    add_body_p(
        doc,
        "Im Rahmen dieses Projekts wurde Reason von der ursprünglichen Borland/Embarcadero C++ Builder Umgebung "
        "vollständig auf modernes C++17 und das Qt 6 Framework portiert. Die neue Version nutzt Qt Creator 16 (Enterprise) "
        "mit CMake und Ninja, native 64-Bit-Arithmetik sowie direkte OpenGL-Hardwarebeschleunigung für 3D-Flächenplots."
    )

    add_body_p(doc, "Kernmerkmale von Reason v0.82 (Qt 6 Edition):", bold_prefix="Zentrale Funktionen: ")
    add_bullet_p(doc, "Vollständige DoE-Analyse für beliebige Parameteranzahlen (4 bis über 60 Dimensionen).", "Multidimensionalität: ")
    add_bullet_p(doc, "Inverse-Distance-Weighting (Shepard-Verfahren) mit einstellbaren Stützstellen und Varianzbändern.", "Ersatzmodellierung: ")
    add_bullet_p(doc, "Hardwarebeschleunigte 3D-Mesh-Darstellung mit 15 wissenschaftlichen Farbpaletten (LUT).", "OpenGL 3D-Visualisierung: ")
    add_bullet_p(doc, "Echtzeit-Schnittkurven und Vorhersage bei simultaner Verstellung beliebiger Eingangsparameter.", "Interaktiver Equalizer: ")
    add_bullet_p(doc, "Automatische Modellanpassung ohne externe Testdaten durch LOOCV mit R²-, RMSE- und MAE-Ausgabe.", "Leave-One-Out Validierung: ")

    add_callout(
        doc,
        "Alle GUI-Elemente (Radiobuttons für Achsen, Zielgrößen, Schieberegler und Equalizer-Karten) werden beim "
        "Öffnen einer Datei dynamisch aus den Spalten des Datensatzes aufgebaut. Reason passt sich damit nahtlos "
        "an verschiedenste Messreihen an.",
        title="Dynamisches Interface:"
    )

    # -------------------------------------------------------------------------
    # KAPITEL 2: INSTALLATION & SCHNELLSTART
    # -------------------------------------------------------------------------
    p2 = doc.add_paragraph("2. Installation, Systemanforderungen & Schnellstart")
    format_heading_1(p2)

    p2_1 = doc.add_paragraph("2.1 Systemanforderungen")
    format_heading_2(p2_1)
    
    t_sys = doc.add_table(rows=1, cols=2)
    style_table(
        t_sys,
        [2.2, 4.0],
        ["Komponente", "Anforderung"],
        [
            ["Betriebssystem", "Microsoft Windows 10 oder Windows 11 (64-Bit)"],
            ["Prozessor", "x86-64 Dual-Core oder höher (empfohlen: Quad-Core ab 2.5 GHz)"],
            ["Arbeitsspeicher (RAM)", "Mindestens 4 GB (empfohlen: 8 GB oder mehr)"],
            ["Grafikkarte", "OpenGL 2.1 / 3.0 kompatible Grafikkarte (Intel UHD, AMD Radeon oder NVIDIA GeForce)"],
            ["Festplattenspeicher", "Ca. 150 MB für Binärdateien & Bibliotheken"],
            ["Qt-Umgebung (für Dev)", "Qt Creator 16.0.0 (Enterprise), Qt 6.9.0 MinGW 64-Bit, CMake 3.25+, Ninja"]
        ]
    )

    p2_2 = doc.add_paragraph("2.2 Schnellstart der Standalone-Version")
    format_heading_2(p2_2)

    add_body_p(
        doc,
        "Die ausführbare Datei liegt im Build-Verzeichnis des Repositories und wurde mit allen benötigten "
        "Laufzeit-Bibliotheken (DLLs) vorkonfiguriert:"
    )
    add_callout(
        doc,
        "Dateipfad: reason_qt\\build\\reason.exe\n"
        "Die Anwendung kann direkt per Doppelklick im Windows Explorer gestartet werden. Eine Installation "
        "von Qt auf dem Zielrechner ist für den reinen Anwenderbetrieb nicht erforderlich.",
        title="Ausführbare Datei:",
        bg_hex="EAFAF1",
        border_color="27AE60"
    )

    add_body_p(
        doc,
        "Beim Start ohne Parameter begrüßt Reason den Benutzer mit der Konsolenmeldung '-> Hello user! Please load a data-file'. "
        "Wird ein Dateiname als Kommandozeilenargument übergeben, lädt Reason diesen Datensatz automatisch beim Start."
    )

    # -------------------------------------------------------------------------
    # KAPITEL 3: DATENFORMATE
    # -------------------------------------------------------------------------
    p3 = doc.add_paragraph("3. Datenformate (.rsn, .txt, .csv) & Dynamische GUI-Erzeugung")
    format_heading_1(p3)

    add_body_p(
        doc,
        "Reason liest Messdaten und DoE-Tabellen in flexiblen Textformaten ein. Unterstützt werden Tabulator- "
        "und Semikolon-getrennte Werte sowie europäische (Komma) und angloamerikanische (Punkt) Dezimaltrennzeichen."
    )

    p3_1 = doc.add_paragraph("3.1 Das Reason-eigene .rsn / .txt Dateiformat")
    format_heading_2(p3_1)

    add_body_p(
        doc,
        "Eine typische Datei besteht aus einer Namenszeile, einer Richtungszeile (Flags) und den Datenzeilen:"
    )

    add_callout(
        doc,
        "Zeile 1 (Namen):  Name    X       Y       rpm     V1\n"
        "Zeile 2 (Flags):  Flag    i       i       i       o\n"
        "Zeile 3 (Wert 1): 1       100     1500    900     3.58667\n"
        "Zeile 4 (Wert 2): 2       100     1400    900     3.56333\n"
        "...\n"
        "Bedeutung der Flags: 'i' = Input-Parameter (Eingangsgröße); 'o' = Output-Parameter (Zielgröße).",
        title="Format-Spezifikation:",
        bg_hex="F8F9F9",
        border_color="7F8C8D"
    )

    p3_2 = doc.add_paragraph("3.2 Mitgelieferte Beispieldatensätze")
    format_heading_2(p3_2)

    add_bullet_p(
        doc,
        "Enthält 132 Datenpunkte und 18 Parameter (LSA, WSA, WSG, DABKUPP, WABKUPP, AMASS, DeltaLE, "
        "SCHADVOLUMEN, STEGBREITE, DLO, VSEK, VSEKs, TG, TGs, TI, TIs, MUS, MUSs). Eignet sich hervorragend "
        "für hochdimensionale 3D-Flächenanalysen und den Optimierungs-Equalizer.",
        "Sacklochopt_100mu_DSA06_latinhypercube.rsn: "
    )
    add_bullet_p(
        doc,
        "Windkanal-Messdaten mit 120 Datenpunkten und 4 Parametern (X, Y, rpm, V1). Eignet sich zur Demonstration "
        "der automatischen Anpassung der Radiobutton-Leisten bei kleineren Datensätzen.",
        "Einmessung-Windokan 1Section1Ebene.txt: "
    )

    p3_3 = doc.add_paragraph("3.3 Dynamische Generierung der Bedienelemente")
    format_heading_2(p3_3)

    add_body_p(
        doc,
        "Sobald über 'Files -> Load Data' eine neue Datei geladen wird, führt Reason die Methode populateAllParameterLists() aus. "
        "Dabei werden alle bestehenden Radiobuttons aus den Layouts und ButtonGroups sauber gelöscht und für jeden Parameter "
        "im Datensatz neue Radiobuttons mit den echten Namen aus der Kopfzeile erzeugt. Alle Spalten sind in scrollbare Bereiche "
        "(QScrollArea) eingebettet, sodass auch Dateien mit 50 oder mehr Parametern übersichtlich bedienbar bleiben."
    )

    # -------------------------------------------------------------------------
    # KAPITEL 4: AUFBAU DER BENUTZEROBERFLÄCHE
    # -------------------------------------------------------------------------
    p4 = doc.add_paragraph("4. Aufbau der Benutzeroberfläche & Menü-Referenz")
    format_heading_1(p4)

    add_body_p(
        doc,
        "Die Benutzeroberfläche von Reason gliedert sich in drei Hauptzonen: die Menüleiste am oberen Rand, "
        "das zentrale Registerkarten-System (7 Tabs) und die Status- und Diagnose-Konsole am unteren Fensterrand."
    )

    p4_1 = doc.add_paragraph("4.1 Vollständige Menü-Übersicht")
    format_heading_2(p4_1)

    t_menu = doc.add_table(rows=1, cols=3)
    style_table(
        t_menu,
        [1.6, 2.2, 2.4],
        ["Hauptmenü", "Menüpunkt", "Funktion / Wirkung"],
        [
            ["Files", "Load Data", "Öffnet den Dateidialog zum Laden von .rsn, .txt oder .csv Daten."],
            ["Files", "Load Rates", "Lädt zeitabhängige Ratenverläufe für die Rate-Shaping Analyse."],
            ["Files", "Load Geometries", "Importiert Geometriedaten für Strömungsquerschnitte."],
            ["Files", "Which File?", "Zeigt den vollständigen Pfad der aktuell geladenen Datei in der Konsole."],
            ["Files", "Generate Grid", "Erzeugt ein reguläres DoE-Abtastgitter über den Parameterraum."],
            ["Files", "Save Results", "Speichert geänderte Datensätze oder Modellergebnisse ab."],
            ["Files", "Exit", "Beendet die Anwendung."],
            ["Statistics", "Use Boundary", "Aktiviert die Beschränkung der Analyse auf definierte Grenzwerte."],
            ["Statistics", "Keep Min/Max-Values", "Fixiert die Achsenskalierungen über mehrere Neuberechnungen."],
            ["Statistics", "Show Mean-Value", "Blendet Mittelwert-Linien in den Diagrammen ein."],
            ["Statistics", "Correlation Analysis", "Öffnet das Dialogfenster für multivariante Korrelationsmatrizen."],
            ["Statistics", "Pareto Analysis", "Berechnet Pareto-optimale Parametersätze."],
            ["Statistics", "Plot Additional Info", "Aktiviert zusätzliche statistische Kennwerte im Plot."],
            ["Solver", "Show Error", "Schaltet im 3D-OpenGL-Plot zwischen Zielwert und lokalem Modellfehler um."],
            ["Solver", "LOOCV Single Point", "Führt eine Leave-One-Out Validierung für einen Einzelschnitt durch."],
            ["Solver", "LOOCV All Points", "Führt eine vollständige Kreuzvalidierung über alle Messpunkte durch."],
            ["Solver", "Check Number of Sup.Points", "Scannt die Genauigkeit über variierende Stützstellenanzahl."],
            ["Solver", "Solver Settings", "Öffnet den Dialog für DoE-Parameter, Stützpunkte und Wichtungsfunktionen."],
            ["Results-2D", "Fire / Ice / Grass", "Wählt das Farbschema für 2D-Diagramme (Rot-, Blau- oder Grüntöne)."],
            ["Results-2D", "Copy to Clipboard", "Kopiert die aktuelle 2D-Grafik in die Windows-Zwischenablage."],
            ["Results-3D", "15 Farbpaletten", "Autumn, Blue, Summer, Pink, Bone, Cool, Copper, Gray, Green, Jet, Hot, Red, Spring, Winter, Rainbow."],
            ["Results-3D", "Copy to File", "Erstellt einen hochauflösenden PNG-Snapshot der 3D-OpenGL-Ansicht."],
            ["Results-3D", "Legend Position", "Platziert die Farblegende wahlweise rechts oder links."],
            ["Help", "About", "Zeigt Programminformationen und Copyright (frank.rueckert@htwsaar.de)."]
        ]
    )

    doc.add_page_break()

    # -------------------------------------------------------------------------
    # KAPITEL 5: DIE ANALYSE- UND VISUALISIERUNGS-MODULE
    # -------------------------------------------------------------------------
    p5 = doc.add_paragraph("5. Die Analyse- und Visualisierungs-Module")
    format_heading_1(p5)

    # 5.1 Anthill Plot
    p5_1 = doc.add_paragraph("5.1 Anthill Plot (Punkthaufen & Korrelationsanalyse)")
    format_heading_2(p5_1)

    add_body_p(
        doc,
        "Das Modul Anthill Plot (Ameisenhaufen-Diagramm) dient der schnellen paarweisen Gegenüberstellung "
        "zweier Parameter. Es visualisiert Punktwolken von Mess- oder Simulationsdaten und berechnet auf Knopfdruck "
        "eine lineare Regressionsgerade."
    )

    add_figure(
        doc,
        os.path.join(shots_dir, "qt_anthill_verified.png"),
        "Abbildung 1: Anthill Plot mit X- und Y-Parameterauswahl, Messpunkten (rot) und Regressionsgerade (gestrichelt)."
    )

    add_body_p(doc, "Bedienungsschritte:", bold_prefix="Anleitung: ")
    add_bullet_p(doc, "Wähle in der linken Radiobutton-Liste den Parameter für die X-Achse (z. B. WSA).", "1. X-Achse wählen: ")
    add_bullet_p(doc, "Wähle in der rechten Radiobutton-Liste den Parameter für die Y-Achse (z. B. DeltaLE).", "2. Y-Achse wählen: ")
    add_bullet_p(doc, "Klicke auf den Button 'Correlate', um die Ausgleichsgerade einzublenden und Steigung sowie Korrelation in der Konsole auszugeben.", "3. Korrelation berechnen: ")
    add_bullet_p(doc, "Über die Felder 'X-Axis Min/Max-Values' und 'Y-Axis Min/Max-Values' am unteren Rand können manuelle Grenzwerte eingegeben und mit 'Use' aktiviert werden.", "4. Skalierung anpassen: ")

    # 5.2 Distribution
    p5_2 = doc.add_paragraph("5.2 Distribution (Häufigkeitsverteilung & Grenzwerte)")
    format_heading_2(p5_2)

    add_body_p(
        doc,
        "Das Modul Distribution zeigt die statistische Häufigkeitsverteilung ausgewählter Messgrößen in Form "
        "einer stetig ausgefüllten roten Verteilungskurve. Es erlaubt die Eingabe von Klassengrößen (Number of Columns) "
        "und Grenzwerten (Boundary) zur Filterung."
    )

    add_figure(
        doc,
        os.path.join(shots_dir, "qt_distribution_verified.png"),
        "Abbildung 2: Distribution-Tab mit roter Verteilungskurve, Säulenanzahl und Min/Max-Werteingaben."
    )

    add_body_p(doc, "Bedienungsschritte:", bold_prefix="Anleitung: ")
    add_bullet_p(doc, "Wähle in 'Boundary-Parameters' den Filterparameter und in 'Plot-Parameters' die darzustellende Größe.", "1. Parameter wählen: ")
    add_bullet_p(doc, "Gib unter 'Number of Columns' die Anzahl der diskreten Klassen ein (Standard: 20).", "2. Auflösung wählen: ")
    add_bullet_p(doc, "Klicke auf 'Replot', um die Verteilungskurve neu zu berechnen.", "3. Aktualisieren: ")

    doc.add_page_break()

    # 5.3 Parameter Variation (3D OpenGL)
    p5_3 = doc.add_paragraph("5.3 Parameter Variation (3D-OpenGL-Ersatzmodell)")
    format_heading_2(p5_3)

    add_body_p(
        doc,
        "Das Modul Parameter Variation ist das visuelle Herzstück von Reason zur Exploration zweidimensionaler "
        "Ersatzmodell-Flächen. Es berechnet ein engmaschiges Interpolationsnetz über zwei frei wählbare Parameter "
        "und projiziert die Zielgröße dreidimensional in den Raum."
    )

    add_figure(
        doc,
        os.path.join(shots_dir, "qt_surface3d_verified.png"),
        "Abbildung 3: Interaktive 3D-OpenGL-Fläche mit projizierten Tick-Werten, Achsenbeschriftung und Farbskala."
    )

    add_body_p(doc, "Besondere Eigenschaften des OpenGL-Widgets:", bold_prefix="3D-Funktionen: ")
    add_bullet_p(doc, "Halte die linke Maustaste gedrückt und bewege die Maus, um das Modell frei in Elevation und Azimut zu drehen.", "Interaktive Drehung: ")
    add_bullet_p(doc, "Halte die rechte Maustaste gedrückt, um das Koordinatensystem in der Bildebene zu verschieben.", "Verschiebung (Pan): ")
    add_bullet_p(doc, "Drehe das Mausrad oder nutze die Tasten '+' und '-', um stufenlos hinein- oder herauszuzoomen. Die Taste 'R' setzt die Ansicht zurück.", "Zoom: ")
    add_bullet_p(doc, "Die Rasterwerte beider Eingangsachsen werden mittels 3D-Projektionsmatrix direkt an die Achsenkanten gezeichnet.", "Projizierte Werte: ")
    add_bullet_p(doc, "Rechts zeigt eine vertikale Farbleiste die Minima und Maxima der Zielgröße (z. B. 0.0573 bis 0.1002 für STEGBREITE).", "Farbskala & Legende: ")
    add_bullet_p(doc, "Über 'Results-3D' kann jederzeit zwischen 15 verschiedenen Farbpaletten gewechselt werden.", "Colormaps: ")
    add_bullet_p(doc, "Über 'Solver -> Show Error' wechselt der Plot von der Zielwertfläche auf die lokale Schätzfehlerfläche.", "Fehlerdarstellung: ")

    doc.add_page_break()

    # 5.4 Optimisation (Equalizer)
    p5_4 = doc.add_paragraph("5.4 Optimisation (Interaktives Multi-Parameter-Equalizer Dashboard)")
    format_heading_2(p5_4)

    add_body_p(
        doc,
        "Das Modul Optimisation (im Originalcode als 'Experience' bezeichnet) bietet eine ganzheitliche "
        "Echtzeit-Steuerung über alle Eingangsparameter gleichzeitig. Es visualisiert für jeden Eingangsparameter "
        "einen 1D-Schnitt durch das Ersatzmodell, während alle übrigen Parameter auf ihren aktuellen Werten festgehalten werden."
    )

    add_figure(
        doc,
        os.path.join(shots_dir, "qt_optimisation_verified.png"),
        "Abbildung 4: Optimisation Dashboard mit Zielwertanzeige (links), Genauigkeitsregler und interaktiven Eingangskarten (rechts)."
    )

    add_body_p(doc, "Aufbau und Bedienung:", bold_prefix="Anleitung zum Equalizer: ")
    add_bullet_p(doc, "Im Kasten 'Experience-Result' oben links wird der berechnete Zielwert in großer, blauer Schrift angezeigt (z. B. STEGBREITE = 0.079848).", "Zielwert-Display: ")
    add_bullet_p(doc, "In der scrollbaren Liste 'Experience-Parameter' links kann der gewünschte Output-Parameter ausgewählt werden.", "Zielgröße wählen: ")
    add_bullet_p(doc, "Jede Karte im Hauptbereich repräsentiert einen Eingangsparameter (LSA, WSA, WSG, DABKUPP, WABKUPP, AMASS).", "Eingangs-Karten: ")
    add_bullet_p(doc, "Wird ein Schieberegler bewegt, berechnet Reason die Vorhersage sofort in Echtzeit neu. Der grüne Fokuspunkt und das Fadenkreuz wandern mit.", "Live-Slider: ")
    add_bullet_p(doc, "Werte können auch direkt in die blauen Textfelder eingetippt werden. Der Slider springt nach Enter automatisch an die richtige Position.", "Direkteingabe: ")
    add_bullet_p(doc, "Die grüne Kurve zeigt das Modellverhalten, die roten gestrichelten Linien zeigen die lokalen Konfidenzbänder (Varianz).", "Fehlerbänder: ")

    doc.add_page_break()

    # 5.5 Sensitivity
    p5_5 = doc.add_paragraph("5.5 Sensitivity (Sensitivitätsanalyse)")
    format_heading_2(p5_5)

    add_body_p(
        doc,
        "Das Modul Sensitivity analysiert die Empfindlichkeit des Systems gegenüber Änderungen der einzelnen Parameter. "
        "Es stellt in einem zweifarbigen Balkendiagramm dar, wie stark die Zielgröße bei minimaler (rot) bzw. maximaler (blau) "
        "Auslenkung des jeweiligen Parameters reagiert."
    )

    add_figure(
        doc,
        os.path.join(shots_dir, "qt_sensitivity_verified.png"),
        "Abbildung 5: Sensitivity-Balkendiagramm (rot = Min-Wert, blau = Max-Wert) mit numerischer Auswertungstabelle."
    )

    add_body_p(doc, "Tabellarische Kennzahlen:", bold_prefix="Auswertung: ")
    add_body_p(
        doc,
        "Unter dem Diagramm fasst eine Tabelle die Parameter mit ihrer Index-Nummer, dem Mittelwert 'mean(In)', "
        "dem Minimum 'min(In)' und dem Maximum 'max(In)' zusammen. Dadurch erkennt der Ingenieur sofort die dominanten "
        "Haupteinflussfaktoren des Prozesses."
    )

    # 5.6 Validation & 5.7 Rate Shaping
    p5_6 = doc.add_paragraph("5.6 Validation & Leave-One-Out Cross-Validation (LOOCV)")
    format_heading_2(p5_6)

    add_body_p(
        doc,
        "Im Tab Validation kann die Modellgüte ohne externen Validierungsdatensatz rigoros überprüft werden. "
        "Beim Leave-One-Out Verfahren wird jeder Messpunkt einmalig aus der Basis entfernt, das Modell neu aufgestellt "
        "und der Fehler auf den ausgelassenen Punkt ermittelt. Als statistische Gütekriterien werden der Root Mean Squared Error (RMSE), "
        "der mittlere absolute Fehler (MAE) und das Bestimmtheitsmaß R² berechnet und im 'Predicted vs. Measured' Streudiagramm "
        "entlang der 45°-Winkelhalbierenden geplottet."
    )

    p5_7 = doc.add_paragraph("5.7 Rate Shaping")
    format_heading_2(p5_7)

    add_body_p(
        doc,
        "Das Modul Rate Shaping erlaubt den Import und Vergleich transienter Ratenverläufe (z. B. Einspritzratenverlauf "
        "eines Injektors über der Zeit in Millisekunden). Über 'Files -> Load Rates' können experimentelle Referenzkurven "
        "überlagert werden, um Boot- und Hauptinjektionsphasen aufeinander abzustimmen."
    )

    doc.add_page_break()

    # -------------------------------------------------------------------------
    # KAPITEL 6: MATHEMATISCHE GRUNDLAGEN
    # -------------------------------------------------------------------------
    p6 = doc.add_paragraph("6. Mathematische Grundlagen & Algorithmen")
    format_heading_1(p6)

    add_body_p(
        doc,
        "Die Kernnumerik von Reason basiert auf dem modifizierten Inverse-Distance-Weighting (IDW) Verfahren "
        "nach Donald Shepard, erweitert um adaptive Stützstellenbegrenzung und multivariante Wichtungsfunktionen."
    )

    add_callout(
        doc,
        "1. Normierung des Abstandsvektors im N-dimensionalen Raum:\n"
        "   d_i = sqrt( sum_{p=1}^N ( (x_p - X_{i,p}) / (max_p - min_p) )^2 )\n\n"
        "2. Wichtungsfaktor für die k nächsten Stützstellen:\n"
        "   w_i = 1.0 / ( (d_i)^exponent + epsilon )\n\n"
        "3. Interpolierter Funktionswert an der Stelle x:\n"
        "   y(x) = ( sum_{i=1}^k w_i * Y_i ) / ( sum_{i=1}^k w_i )\n\n"
        "4. Schätzfehler / Varianzband:\n"
        "   sigma(x) = sqrt( sum_{i=1}^k w_i * (Y_i - y(x))^2 / (sum_{i=1}^k w_i) )",
        title="Mathematische Formulierung (ReasonSolver):",
        bg_hex="F4F6F6",
        border_color="1A5276"
    )

    add_body_p(
        doc,
        "Vorteile dieses Ansatzes: Im Gegensatz zu neuronalen Netzen benötigt das IDW-Verfahren keine iterative "
        "Trainingsphase und ist exakt an den Stützstellen (kein Informationsverlust an bekannten Messdaten). "
        "Durch die Begrenzung auf die k nächsten Nachbarn (über den 'Accuracy'-Schieberegler zwischen 3 und 50 wählbar) "
        "erfolgt die Berechnung selbst bei tausenden Punkten in wenigen Millisekunden."
    )

    # -------------------------------------------------------------------------
    # KAPITEL 7: ENTWICKLERANLEITUNG
    # -------------------------------------------------------------------------
    p7 = doc.add_paragraph("7. Entwickleranleitung: Kompilieren im Qt Creator 16")
    format_heading_1(p7)

    add_body_p(
        doc,
        "Das Projekt wurde vollständig modernisiert und für Qt Creator 16.0.0 (Enterprise) vorbereitet. "
        "Sowohl CMake als auch qmake werden unterstützt."
    )

    add_body_p(doc, "Schritt-für-Schritt Bauanleitung mit CMake:", bold_prefix="Projekt öffnen: ")
    add_bullet_p(doc, "Starte Qt Creator 16.", "1. Qt Creator starten: ")
    add_bullet_p(doc, "Wähle 'Datei -> Datei oder Projekt öffnen...' und navigiere zu reason_qt\\CMakeLists.txt.", "2. Projektdatei wählen: ")
    add_bullet_p(doc, "Wähle das Kit 'Desktop Qt 6.9.0 MinGW 64-bit'.", "3. Build-Kit konfigurieren: ")
    add_bullet_p(doc, "Drücke 'Strg+B' (Projekt erstellen) oder das grüne Start-Dreieck 'Strg+R' zum direkten Ausführen.", "4. Erstellen & Ausführen: ")

    add_callout(
        doc,
        "Befehlszeilen-Build via PowerShell:\n"
        "$env:PATH = 'C:\\Qt\\Tools\\mingw1310_64\\bin;C:\\Qt\\Tools\\CMake_64\\bin;C:\\Qt\\Tools\\Ninja;C:\\Qt\\6.9.0\\mingw_64\\bin;' + $env:PATH\n"
        "cd reason_qt\n"
        "cmake -B build -G Ninja\n"
        "cmake --build build",
        title="Kommandozeilen-Build:",
        bg_hex="E8F8F5",
        border_color="16A085"
    )

    # -------------------------------------------------------------------------
    # KAPITEL 8: KONTAKT
    # -------------------------------------------------------------------------
    p8 = doc.add_paragraph("8. Kontakt, Copyright & Lizenz")
    format_heading_1(p8)

    add_body_p(
        doc,
        "Die Software Reason und diese Dokumentation unterliegen dem Urheberrecht von Prof. Dr.-Ing. Frank Rückert."
    )

    t_contact = doc.add_table(rows=1, cols=2)
    style_table(
        t_contact,
        [2.2, 4.0],
        ["Kontaktfeld", "Angabe"],
        [
            ["Urheber & Entwickler", "Prof. Dr.-Ing. Frank Rückert"],
            ["E-Mail", "frank.rueckert@htwsaar.de"],
            ["Institution", "Hochschule für Technik und Wirtschaft des Saarlandes (htw saar)"],
            ["Fakultät", "Fakultät für Ingenieurwissenschaften"],
            ["GitHub Repository", "https://github.com/FlowDynamics/reason"]
        ]
    )

    # Speichern
    out_docx = os.path.join(base_dir, "Reason_Benutzerhandbuch.docx")
    doc.save(out_docx)
    print(f"Handbuch erfolgreich erstellt: {out_docx}")

if __name__ == "__main__":
    main()
