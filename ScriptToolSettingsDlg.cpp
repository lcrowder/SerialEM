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
  ButtonSetToList(m_strListScripts);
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

int CScriptToolSettingsDlg::ButtonSetToList(CString &listStr)
{
  int ind, num;
  IntVec buttons;
  listStr = "";

  if (mScriptButtonSet.empty()) {
    num = mWinApp->mMacroProcessor->GetNumToolButtons();
    B3DCLAMP(num, 5, MAX_MACROS);
    for (ind = 0; ind < num; ind++)
      buttons.push_back(ind + 1);
    return 1;
  } else {
    for (std::set<int>::iterator it = mScriptButtonSet.begin(); 
      it != mScriptButtonSet.end(); ++it) {
      buttons.push_back(*it);
    }
  }
  for (ind = 0; ind < (int)buttons.size(); ind++) {
    CString scriptNum;
    scriptNum.Format("%d", buttons[ind] + 1);
    if (ind)
      listStr += ",";
    listStr += scriptNum;
  }
  return 0;
}

int CScriptToolSettingsDlg::ValidateScriptList()
{
  CString message;
  int ind, index;
  
  message = m_strListScripts;

  ind = message.Find('#');
  if (ind >= 0)
    message = message.Left(ind);
  int *toSkip = parselist((LPCTSTR)message, &ind);
  if (!toSkip) {
    AfxMessageBox("Bad characters for interpreting entry as a list in " +
      m_strListScripts, MB_EXCLAME);
    return -1;
  }
  if (ind > MAX_MACROS || ind < 5) {
    message.Format("List contains %d scripts, but there must be between 5 and %d.", ind,
      MAX_MACROS);
    AfxMessageBox(message, MB_EXCLAME);
    free(toSkip);
    return 1;
  } else {
    mScriptButtonSet.clear();
    for (index = 0; index < ind; index++)
      mScriptButtonSet.insert(toSkip[index] - 1);
  }
  free(toSkip);
  return 0;
}



