
// EngineTrackerDlg.h : header file
//

#pragma once
#include "ChartCtrl\ChartCtrl.h"
#include "ChartCtrl\ChartLineSerie.h"
#include "ChartCtrl\ChartLabel.h"

#define CPPHTTPLIB_OPENSSL_SUPPORT
#include "httplib.h"

using EngineStats = std::map<std::string, int64_t>;
using AllEngineStats = std::vector<EngineStats>;

// CEngineTrackerDlg dialog
class CEngineTrackerDlg : public CDialogEx
{
// Construction
public:
	CEngineTrackerDlg(CWnd* pParent = nullptr);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ENGINETRACKER_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnClickedOpenSesame();
	afx_msg void OnClickedWassup();
	void Wassup(httplib::Client& client);

private:
	size_t					m_maxStats = 1000;
	std::deque<AllEngineStats> m_stats;
	CChartDateTimeAxis* pBottomAxis;
	CChartStandardAxis* pLeftAxis;
	CChartLineSerie* pMemPf2Series;
	CChartLineSerie* pMemPf1Series;
	CChartLineSerie* pMemSfSeries;
	CChartLineSerie* pMemSf2Series;
	CChartLineSerie* pMemSr6Series;
	CChartLineSerie* pMemTvSeries;
	CChartDateTimeAxis* pLeadsBottomAxis;
	CChartStandardAxis* pLeadsLeftAxis;
	CChartLineSerie* pLeadsPf2Series;
	CChartLineSerie* pLeadsPf1Series;
	CChartLineSerie* pLeadsSfSeries;
	CChartLineSerie* pLeadsSf2Series;
	CChartLineSerie* pLeadsSr6Series;
	CChartLineSerie* pLeadsTvSeries;

protected:
	void Save() const;
	void Load();

public:
	afx_msg void OnCbnSelchangeFrequencyCombo();
	int m_Frequency;
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	CChartCtrl m_memoryChart;
	CChartCtrl m_leadsChart;
	CString pf1Total;
	CString pf2Total;
	CString sfTotal;
	CString sf2Total;
	CString sr6Total;
	CString tvTotal;
};
