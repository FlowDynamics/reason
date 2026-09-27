//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include <tchar.h>
//---------------------------------------------------------------------------
USEFORM("ShowReferenceCurveUnit.cpp", ShowReferenceCurveDlg);
USEFORM("ViewGeometryUnit.cpp", ViewGeometryDlg);
USEFORM("SolverSettingsUnit.cpp", SolverSettingsDlg);
USEFORM("mcp_Unit1.cpp", ReasonsForm);
USEFORM("InputEqualizerUnit.cpp", InputEquilizerDlg);
USEFORM("InfoUnit.cpp", AboutBox);
USEFORM("CopyDlgUnit.cpp", ExCopyDlg);
USEFORM("CheckNSupPUnit.cpp", CheckNSupPDlg);
USEFORM("CorA_Unit1.cpp", CorrelationAnalysisDlg);
USEFORM("LoODlgUnit.cpp", LoODlg);
USEFORM("LoOAllDlgUnit.cpp", LoOAllDlg);
//---------------------------------------------------------------------------
int WINAPI _tWinMain(HINSTANCE, HINSTANCE, LPTSTR, int)
{
	try
	{
		Application->Initialize();
		Application->MainFormOnTaskBar = true;
		Application->CreateForm(__classid(TCheckNSupPDlg), &CheckNSupPDlg);
		Application->CreateForm(__classid(TCorrelationAnalysisDlg), &CorrelationAnalysisDlg);
		Application->CreateForm(__classid(TExCopyDlg), &ExCopyDlg);
		Application->CreateForm(__classid(TAboutBox), &AboutBox);
		Application->CreateForm(__classid(TInputEquilizerDlg), &InputEquilizerDlg);
		Application->CreateForm(__classid(TLoODlg), &LoODlg);
		Application->CreateForm(__classid(TReasonsForm), &ReasonsForm);
		Application->CreateForm(__classid(TLoOAllDlg), &LoOAllDlg);
		Application->CreateForm(__classid(TShowReferenceCurveDlg), &ShowReferenceCurveDlg);
		Application->CreateForm(__classid(TSolverSettingsDlg), &SolverSettingsDlg);
		Application->CreateForm(__classid(TViewGeometryDlg), &ViewGeometryDlg);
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
