// CScriptToolSettingsDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "ScriptToolSettingsDlg.h"
#include "ParameterIO.h"
#include "MacroProcessor.h"
#include "Shared\cfsemshare.h"

#if defined(_DEBUG) && defined(_CRTDBG_MAP_ALLOC)
#define new DEBUG_NEW
#endif


// CScriptToolSettingsDlg dialog

IMPLEMENT_DYNAMIC(CScriptToolSettingsDlg, CBaseDlg)

CScriptToolSettingsDlg::CScriptToolSettingsDlg(CWnd* pParent /*=nullptr*/)
	: CBaseDlg(IDD_SCRIPTTOOLSETTINGS, pParent)
  , m_strName(_T(""))
  , m_iButHeight(0)
  , m_strListScripts(_T(""))
{
  mMacroProcessor = mWinApp->mMacroProcessor;
  mToolButtons = mMacroProcessor->GetToolButtons();
}

CScriptToolSettingsDlg::~CScriptToolSettingsDlg()
{
}

void CScriptToolSettingsDlg::DoDataExchange(CDataExchange* pDX)
{
  CBaseDlg::DoDataExchange(pDX);
  DDX_Text(pDX, IDC_EDIT_SETSCRIPTTOOL_NAME, m_strName);
  DDX_Text(pDX, IDC_EDIT_SETSCRIPTTOOL_BUTHEIGHT, m_iButHeight);
  DDX_Control(pDX, IDC_EDIT_SETSCRIPTTOOL_LIST, m_butListScripts);
  DDX_Text(pDX, IDC_EDIT_SETSCRIPTTOOL_LIST, m_strListScripts);
}


BEGIN_MESSAGE_MAP(CScriptToolSettingsDlg, CBaseDlg)
  ON_EN_KILLFOCUS(IDC_EDIT_SETSCRIPTTOOL_NAME, OnEnKillfocusToolName)
  ON_EN_KILLFOCUS(IDC_EDIT_SETSCRIPTTOOL_BUTHEIGHT, OnEnKillfocusButHeight)
  ON_EN_KILLFOCUS(IDC_EDIT_SETSCRIPTTOOL_LIST, OnEnKillfocusScriptList)
END_MESSAGE_MAP()

BOOL CScriptToolSettingsDlg::OnInitDialog()
{
  CBaseDlg::OnInitDialog();
  mMacroProcessor->ToolButtonListToString(m_strListScripts);
  UpdateData(false);
  SetDefID(45678);    // Disable OK from being default button for non-modal
  return TRUE;
}

void CScriptToolSettingsDlg::OnOK()
{
  //Add code to handle OK button here
  if (ValidateScriptList())
    return;
  CBaseDlg::OnOK();
}

// Inform managing module of closing, or store placement and NULL out pointer
// right here
void CScriptToolSettingsDlg::OnCancel()
{
  //mWinApp->GetScreenShotPlacement();
  //mWinApp->mScreenShotDialog = NULL;
  //DestroyWindow();
  CBaseDlg::OnCancel();
}

// CScriptToolSettingsDlg message handlers

void CScriptToolSettingsDlg::OnEnKillfocusToolName()
{
  UpdateData(true);
  mWinApp->RestoreViewFocus();
}

void CScriptToolSettingsDlg::OnEnKillfocusButHeight()
{
  UpdateData(true);
  mWinApp->RestoreViewFocus();
}


void CScriptToolSettingsDlg::OnEnKillfocusScriptList()
{
  UpdateData(true);
  mWinApp->RestoreViewFocus();
}

int CScriptToolSettingsDlg::ValidateScriptList()
{
  CString message;
  if (mMacroProcessor->ParseScriptList(m_strListScripts, mToolButtons, message)) {
    AfxMessageBox(message, MB_EXCLAME);
    return 1;
  }
  return 0;
}



