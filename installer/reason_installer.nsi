; =============================================================================
; Reason - Scientific DoE, Surrogate Modeling & ONNX Neural Network Workbench
; NSIS Modern UI 2 Installer Script (Windows 64-bit, No Admin Required)
; Author: Prof. Dr.-Ing. Frank U. Rueckert (htw saar)
; =============================================================================

Unicode true
SetCompressor /SOLID lzma

!include "MUI2.nsh"
!include "FileFunc.nsh"

!define APP_NAME "Reason"
!define APP_VERSION "0.82.0"
!define APP_PUBLISHER "Prof. Dr.-Ing. Frank U. Rückert (htw saar)"
!define APP_URL "https://flowdynamics.github.io/reason/"
!define APP_EXE "reason.exe"
!define UNINSTALL_KEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\Reason"

!ifndef DIST_DIR
  !define DIST_DIR "dist"
!endif
!ifndef OUT_INSTALLER
  !define OUT_INSTALLER "Reason_Setup_0.82_win64.exe"
!endif

Name "${APP_NAME} ${APP_VERSION} (64-bit)"
OutFile "${OUT_INSTALLER}"
InstallDir "$LOCALAPPDATA\Programs\Reason"
InstallDirRegKey HKCU "Software\FlowDynamics\Reason" "Install_Dir"
RequestExecutionLevel user
BrandingText "${APP_NAME} ${APP_VERSION} — FlowDynamics / htw saar"

; Icon & Modern UI Settings
!define MUI_ICON "${DIST_DIR}\reason.ico"
!define MUI_UNICON "${DIST_DIR}\reason.ico"
!define MUI_ABORTWARNING
!define MUI_WELCOMEPAGE_TITLE "Welcome to ${APP_NAME} ${APP_VERSION} Setup"
!define MUI_WELCOMEPAGE_TEXT "This wizard installs ${APP_NAME} (Qt 6 64-bit Edition) on your computer.$\r$\n$\r$\n${APP_NAME} is a scientific engineering environment for Design of Experiments (DoE), n-dimensional surrogate modeling, sensitivity analysis, and bidirectional ON/ONNX neural network exchange with Simcenter Amesim.$\r$\n$\r$\nNo administrator privileges or external runtimes are required. Click Next to continue."

!define MUI_FINISHPAGE_RUN "$INSTDIR\${APP_EXE}"
!define MUI_FINISHPAGE_RUN_PARAMETERS "$\"$INSTDIR\examples\Sacklochopt_100mu_DSA06_latinhypercube.rsn$\""
!define MUI_FINISHPAGE_RUN_TEXT "Launch ${APP_NAME} with example DoE dataset"
!define MUI_FINISHPAGE_SHOWREADME "$INSTDIR\Reason_Benutzerhandbuch.pdf"
!define MUI_FINISHPAGE_SHOWREADME_TEXT "Open User Manual (PDF)"
!define MUI_FINISHPAGE_SHOWREADME_NOTCHECKED
!define MUI_FINISHPAGE_LINK "Visit Reason Project Website on GitHub"
!define MUI_FINISHPAGE_LINK_LOCATION "${APP_URL}"

; Installer Pages
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_LICENSE "LICENSE.txt"
!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

; Uninstaller Pages
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES

; Languages
!insertmacro MUI_LANGUAGE "English"
!insertmacro MUI_LANGUAGE "German"

; Version Metadata
VIProductVersion "0.82.0.0"
VIAddVersionKey /LANG=${LANG_ENGLISH} "ProductName" "${APP_NAME}"
VIAddVersionKey /LANG=${LANG_ENGLISH} "CompanyName" "${APP_PUBLISHER}"
VIAddVersionKey /LANG=${LANG_ENGLISH} "FileDescription" "${APP_NAME} Installer (64-bit)"
VIAddVersionKey /LANG=${LANG_ENGLISH} "FileVersion" "${APP_VERSION}"
VIAddVersionKey /LANG=${LANG_ENGLISH} "LegalCopyright" "Copyright (C) Prof. Dr.-Ing. Frank U. Rückert"

; =============================================================================
; Installation Sections
; =============================================================================

Section "Reason Application & Runtime (Required)" SecCore
  SectionIn RO

  SetOutPath "$INSTDIR"
  File /r "${DIST_DIR}\*.*"

  ; Store installation folder
  WriteRegStr HKCU "Software\FlowDynamics\Reason" "Install_Dir" "$INSTDIR"

  ; Create uninstaller
  WriteUninstaller "$INSTDIR\Uninstall.exe"

  ; Register in Windows Apps & Features (HKCU)
  WriteRegStr HKCU "${UNINSTALL_KEY}" "DisplayName" "${APP_NAME} ${APP_VERSION} (64-bit)"
  WriteRegStr HKCU "${UNINSTALL_KEY}" "UninstallString" "$\"$INSTDIR\Uninstall.exe$\""
  WriteRegStr HKCU "${UNINSTALL_KEY}" "QuietUninstallString" "$\"$INSTDIR\Uninstall.exe$\" /S"
  WriteRegStr HKCU "${UNINSTALL_KEY}" "DisplayIcon" "$INSTDIR\reason.ico"
  WriteRegStr HKCU "${UNINSTALL_KEY}" "Publisher" "${APP_PUBLISHER}"
  WriteRegStr HKCU "${UNINSTALL_KEY}" "URLInfoAbout" "${APP_URL}"
  WriteRegStr HKCU "${UNINSTALL_KEY}" "DisplayVersion" "${APP_VERSION}"
  WriteRegDWORD HKCU "${UNINSTALL_KEY}" "NoModify" 1
  WriteRegDWORD HKCU "${UNINSTALL_KEY}" "NoRepair" 1

  ${GetSize} "$INSTDIR" "/S=0K" $0 $1 $2
  IntFmt $0 "0x%08X" $0
  WriteRegDWORD HKCU "${UNINSTALL_KEY}" "EstimatedSize" "$0"

  ; Start Menu Shortcuts
  CreateDirectory "$SMPROGRAMS\Reason"
  CreateShortcut "$SMPROGRAMS\Reason\Reason.lnk" "$INSTDIR\${APP_EXE}" "" "$INSTDIR\reason.ico" 0
  CreateShortcut "$SMPROGRAMS\Reason\Reason (Load Example Dataset).lnk" "$INSTDIR\${APP_EXE}" "$\"$INSTDIR\examples\Sacklochopt_100mu_DSA06_latinhypercube.rsn$\"" "$INSTDIR\reason.ico" 0
  CreateShortcut "$SMPROGRAMS\Reason\Reason User Manual.lnk" "$INSTDIR\Reason_Benutzerhandbuch.pdf"
  CreateShortcut "$SMPROGRAMS\Reason\Uninstall Reason.lnk" "$INSTDIR\Uninstall.exe"
SectionEnd

Section "Desktop Shortcut" SecDesktop
  CreateShortcut "$DESKTOP\Reason.lnk" "$INSTDIR\${APP_EXE}" "" "$INSTDIR\reason.ico" 0
SectionEnd

Section "Associate .rsn and .onnx Files (Open with Reason)" SecAssoc
  ; Register .rsn extension in HKCU\Software\Classes
  WriteRegStr HKCU "Software\Classes\.rsn" "" "Reason.Dataset"
  WriteRegStr HKCU "Software\Classes\Reason.Dataset" "" "Reason DoE Dataset (.rsn)"
  WriteRegStr HKCU "Software\Classes\Reason.Dataset\DefaultIcon" "" "$INSTDIR\reason.ico,0"
  WriteRegStr HKCU "Software\Classes\Reason.Dataset\shell\open\command" "" "$\"$INSTDIR\${APP_EXE}$\" $\"%1$\""

  ; Add "Inspect in Reason" context menu option for .onnx files without overwriting primary handler
  WriteRegStr HKCU "Software\Classes\SystemFileAssociations\.onnx\shell\OpenWithReason" "" "Inspect Neural Network in Reason"
  WriteRegStr HKCU "Software\Classes\SystemFileAssociations\.onnx\shell\OpenWithReason" "Icon" "$INSTDIR\reason.ico"
  WriteRegStr HKCU "Software\Classes\SystemFileAssociations\.onnx\shell\OpenWithReason\command" "" "$\"$INSTDIR\${APP_EXE}$\" $\"%1$\""
SectionEnd

; Descriptions
!insertmacro MUI_FUNCTION_DESCRIPTION_BEGIN
  !insertmacro MUI_DESCRIPTION_TEXT ${SecCore} "Installs Reason 64-bit executable, Qt 6 & OpenGL runtime libraries, user manual, and example DoE / ONNX datasets."
  !insertmacro MUI_DESCRIPTION_TEXT ${SecDesktop} "Creates a shortcut to Reason on your Windows Desktop."
  !insertmacro MUI_DESCRIPTION_TEXT ${SecAssoc} "Associates .rsn dataset files with Reason and adds an 'Inspect Neural Network in Reason' context menu entry for .onnx files."
!insertmacro MUI_FUNCTION_DESCRIPTION_END

; =============================================================================
; Uninstaller Section
; =============================================================================

Section "Uninstall"
  Delete "$DESKTOP\Reason.lnk"
  RMDir /r "$SMPROGRAMS\Reason"
  RMDir /r "$INSTDIR"

  DeleteRegKey HKCU "${UNINSTALL_KEY}"
  DeleteRegKey HKCU "Software\FlowDynamics\Reason"
  DeleteRegKey HKCU "Software\Classes\.rsn"
  DeleteRegKey HKCU "Software\Classes\Reason.Dataset"
  DeleteRegKey HKCU "Software\Classes\SystemFileAssociations\.onnx\shell\OpenWithReason"
SectionEnd
