//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
//---------------------------------------------------------------------------
USEFORM("mcp_Unit1.cpp", ReasonsForm);
USEFORM("CorA_Unit1.cpp", CorrelationAnalysisDlg);
USEFORM("InfoUnit.cpp", AboutBox);
USEFORM("InputEqualizerUnit.cpp", InputEquilizerDlg);
USEFORM("CopyDlgUnit.cpp", ExCopyDlg);
USEFORM("LoODlgUnit.cpp", LoODlg);
USEFORM("SolverSettingsUnit.cpp", SolverSettingsDlg);
USEFORM("ViewGeometryUnit.cpp", ViewGeometryDlg);
USEFORM("LoOAllDlgUnit.cpp", LoOAllDlg);
USEFORM("CheckNSupPUnit.cpp", CheckNSupPDlg);
USEFORM("ShowReferenceCurveUnit.cpp", ShowReferenceCurveDlg);
//---------------------------------------------------------------------------
WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
        try
        {
                 Application->Initialize();
                 Application->Title = "reason";
                 Application->HelpFile = "HELP\\REASON.HLP";
                 Application->CreateForm(__classid(TReasonsForm), &ReasonsForm);
                 Application->CreateForm(__classid(TCorrelationAnalysisDlg), &CorrelationAnalysisDlg);
                 Application->CreateForm(__classid(TAboutBox), &AboutBox);
                 Application->CreateForm(__classid(TInputEquilizerDlg), &InputEquilizerDlg);
                 Application->CreateForm(__classid(TExCopyDlg), &ExCopyDlg);
                 Application->CreateForm(__classid(TLoODlg), &LoODlg);
                 Application->CreateForm(__classid(TSolverSettingsDlg), &SolverSettingsDlg);
                 Application->CreateForm(__classid(TViewGeometryDlg), &ViewGeometryDlg);
                 Application->CreateForm(__classid(TLoOAllDlg), &LoOAllDlg);
                 Application->CreateForm(__classid(TCheckNSupPDlg), &CheckNSupPDlg);
                 Application->CreateForm(__classid(TShowReferenceCurveDlg), &ShowReferenceCurveDlg);
                 Application->Run();
        }
        catch (Exception &exception)
        {
                 Application->ShowException(&exception);
        }
        catch (...)
        {
                 try
                 {
                         throw Exception("");
                 }
                 catch (Exception &exception)
                 {
                         Application->ShowException(&exception);
                 }
        }
        return 0;
}
//---------------------------------------------------------------------------
