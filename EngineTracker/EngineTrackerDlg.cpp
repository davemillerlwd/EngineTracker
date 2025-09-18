
// EngineTrackerDlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "EngineTracker.h"
#include "EngineTrackerDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CEngineTrackerDlg dialog



CEngineTrackerDlg::CEngineTrackerDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_ENGINETRACKER_DIALOG, pParent)
	, m_Frequency(1)
	, pf1Total(_T(""))
	, pf2Total(_T(""))
	, sfTotal(_T(""))
	, sf2Total(_T(""))
	, sr6Total(_T(""))
	, tvTotal(_T(""))
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CEngineTrackerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_CBIndex(pDX, IDC_FREQUENCY_COMBO, m_Frequency);
	DDX_Control(pDX, IDC_MEMORY_CHART, m_memoryChart);
	DDX_Control(pDX, IDC_LEADS_CHART, m_leadsChart);
	DDX_Text(pDX, IDC_PF1_TOTAL, pf1Total);
	DDX_Text(pDX, IDC_PF2_TOTAL, pf2Total);
	DDX_Text(pDX, IDC_SF_TOTAL, sfTotal);
	DDX_Text(pDX, IDC_SR6_TOTAL, sr6Total);
	DDX_Text(pDX, IDC_TV_TOTAL, tvTotal);
	DDX_Text(pDX, IDC_SF2_TOTAL, sf2Total);
}

BEGIN_MESSAGE_MAP(CEngineTrackerDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_OPEN_SESAME, &CEngineTrackerDlg::OnClickedOpenSesame)
	ON_BN_CLICKED(IDC_WASSUP, &CEngineTrackerDlg::OnClickedWassup)
	ON_CBN_SELCHANGE(IDC_FREQUENCY_COMBO, &CEngineTrackerDlg::OnCbnSelchangeFrequencyCombo)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CEngineTrackerDlg message handlers
const COLORREF rgbRed = 0x000000FF;
const COLORREF rgbOrange = 0x00026AFD;
const COLORREF rgbGreen = 0x0000FF00;
const COLORREF rgbDarkGreen = 0x00008000;
const COLORREF rgbBlue = 0x00FF0000;
const COLORREF rgbYellow = 0x0000FFFF;
const COLORREF rgbPurple = 0x0099004C;
const COLORREF rgbBlack = 0x00000000;
const COLORREF rgbWhite = 0x00FFFFFF;

BOOL CEngineTrackerDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	m_memoryChart.EnableRefresh(true);
	pBottomAxis = m_memoryChart.CreateDateTimeAxis(CChartCtrl::BottomAxis);
	pBottomAxis->SetAutomatic(TRUE);
	pLeftAxis = m_memoryChart.CreateStandardAxis(CChartCtrl::LeftAxis);
	pLeftAxis->SetAutomatic(TRUE);

	pMemPf2Series = m_memoryChart.CreateLineSerie();
	pMemPf2Series->ClearSerie();
	pMemPf2Series->SetColor(rgbBlue);
	pMemPf2Series->SetWidth(5);
	pMemPf1Series = m_memoryChart.CreateLineSerie();
	pMemPf1Series->ClearSerie();
	pMemPf1Series->SetColor(rgbRed);
	pMemPf1Series->SetWidth(5);
	pMemSfSeries = m_memoryChart.CreateLineSerie();
	pMemSfSeries->ClearSerie();
	pMemSfSeries->SetColor(rgbGreen);
	pMemSfSeries->SetWidth(5);
	pMemSr6Series = m_memoryChart.CreateLineSerie();
	pMemSr6Series->ClearSerie();
	pMemSr6Series->SetColor(rgbPurple);
	pMemSr6Series->SetWidth(5);
	pMemTvSeries = m_memoryChart.CreateLineSerie();
	pMemTvSeries->ClearSerie();
	pMemTvSeries->SetColor(rgbOrange);
	pMemTvSeries->SetWidth(5);
	pMemSf2Series = m_memoryChart.CreateLineSerie();
	pMemSf2Series->ClearSerie();
	pMemSf2Series->SetColor(rgbDarkGreen);
	pMemSf2Series->SetWidth(5);

	m_leadsChart.EnableRefresh(true);
	pLeadsBottomAxis = m_leadsChart.CreateDateTimeAxis(CChartCtrl::BottomAxis);
	pLeadsBottomAxis->SetAutomatic(TRUE);
	pLeadsLeftAxis = m_leadsChart.CreateStandardAxis(CChartCtrl::LeftAxis);
	pLeadsLeftAxis->SetAutomatic(TRUE);

	pLeadsSr6Series = m_leadsChart.CreateLineSerie();
	pLeadsSr6Series->ClearSerie();
	pLeadsSr6Series->SetColor(rgbPurple);
	pLeadsSr6Series->SetWidth(5);
	pLeadsPf2Series = m_leadsChart.CreateLineSerie();
	pLeadsPf2Series->ClearSerie();
	pLeadsPf2Series->SetColor(rgbBlue);
	pLeadsPf2Series->SetWidth(5);
	pLeadsSfSeries = m_leadsChart.CreateLineSerie();
	pLeadsSfSeries->ClearSerie();
	pLeadsSfSeries->SetColor(rgbGreen);
	pLeadsSfSeries->SetWidth(5);
	pLeadsPf1Series = m_leadsChart.CreateLineSerie();
	pLeadsPf1Series->ClearSerie();
	pLeadsPf1Series->SetColor(rgbRed);
	pLeadsPf1Series->SetWidth(5);
	pLeadsTvSeries = m_leadsChart.CreateLineSerie();
	pLeadsTvSeries->ClearSerie();
	pLeadsTvSeries->SetColor(rgbOrange);
	pLeadsTvSeries->SetWidth(5);
	pLeadsSf2Series = m_leadsChart.CreateLineSerie();
	pLeadsSf2Series->ClearSerie();
	pLeadsSf2Series->SetColor(rgbDarkGreen);
	pLeadsSf2Series->SetWidth(5);

	Load();
	OnTimer(99);

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CEngineTrackerDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CEngineTrackerDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CEngineTrackerDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CEngineTrackerDlg::OnClickedOpenSesame()
{
	httplib::Client prod1("https://prod.herolab.online");
	auto result = prod1.Get("/api/scoobydoo/opensesame");
	httplib::Client prod2("https://prod2.herolab.online");
	auto result2 = prod2.Get("/api/scoobydoo/opensesame");
	httplib::Client prod3("https://prod3.herolab.online");
	auto result3 = prod3.Get("/api/scoobydoo/opensesame");
}

uint32_t pf1TotalLeads = 0;
uint32_t pf2TotalLeads = 0;
uint32_t sfTotalLeads = 0;
uint32_t sf2TotalLeads = 0;
uint32_t sr6TotalLeads = 0;
uint32_t tvTotalLeads = 0;

void CEngineTrackerDlg::Wassup(httplib::Client& client)
{
	AllEngineStats allEngineStats;
	auto result = client.Post("/api/scoobydoo/wassup-engine", "{\"login\":\"Eldr!tch.W0lf\",\"password\":\"^Eldr!tch.W0lf$\"}", "application/json");
	if(!result)
	{
		return;
	}
	rapidjson::Document doc;
	doc.Parse(result.value().body.c_str());
	if(!doc.IsObject())
	{
		OnClickedOpenSesame();
		OnClickedWassup();
		return;
	}
	if(!doc.GetObject().HasMember("stats"))
	{
		return;
	}
	auto stats = doc.GetObject()["stats"].GetArray();
	double pf2Memory = 0;
	double sfMemory = 0;
	double sf2Memory = 0;
	double sr6Memory = 0;
	double pf1Memory = 0;
	double tvMemory = 0;
	double pf2Leads = 0;
	double sfLeads = 0;
	double sf2Leads = 0;
	double sr6Leads = 0;
	double pf1Leads = 0;
	double tvLeads = 0;
	COleDateTime date;
	for(auto& stat : stats)
	{
		EngineStats engineStats;
		auto obj = stat.GetObject();
		for(auto& item : obj)
		{
			if(item.value.IsInt64())
			{
				engineStats.insert(std::make_pair(item.name.GetString(), item.value.GetInt64()));
			}
		}
		switch(obj["gameId"].GetUint())
		{
		case 1: // sf
			sfMemory = std::max(sfMemory, obj["privateMemory"].GetDouble());
			sfLeads = std::max(sfLeads, obj["leadCount"].GetDouble());
			sfTotalLeads += (uint32_t)obj["leadCount"].GetDouble();
			break;
		case 3: // pf1
			pf1Memory = std::max(pf1Memory, obj["privateMemory"].GetDouble());
			pf1Leads = std::max(pf1Leads, obj["leadCount"].GetDouble());
			pf1TotalLeads += (uint32_t)obj["leadCount"].GetDouble();
			break;
		case 13: // pf2
			pf2Memory = std::max(pf2Memory, obj["privateMemory"].GetDouble());
			pf2Leads = std::max(pf2Leads, obj["leadCount"].GetDouble());
			pf2TotalLeads += (uint32_t)obj["leadCount"].GetDouble();
			break;
		case 15: // sr6
			sr6Memory = std::max(sr6Memory, obj["privateMemory"].GetDouble());
			sr6Leads = std::max(sr6Leads, obj["leadCount"].GetDouble());
			sr6TotalLeads += (uint32_t)obj["leadCount"].GetDouble();
			break;
		case 30: // tv
			tvMemory = std::max(tvMemory, obj["privateMemory"].GetDouble());
			tvLeads = std::max(tvLeads, obj["leadCount"].GetDouble());
			tvTotalLeads += (uint32_t)obj["leadCount"].GetDouble();
			break;
		case 31: // sf2
			sf2Memory = std::max(sf2Memory, obj["privateMemory"].GetDouble());
			sf2Leads = std::max(sf2Leads, obj["leadCount"].GetDouble());
			sf2TotalLeads += (uint32_t)obj["leadCount"].GetDouble();
			break;
		}
		allEngineStats.emplace_back(engineStats);
		date = COleDateTime((time_t)engineStats["timestamp"]);
	}
	if(date.GetYear() > 2021)
	{
		while(m_stats.size() > m_maxStats)
		{
			m_stats.pop_front();
		}
		if(pf2Memory > 0 || pf2Leads > 0)
		{
			pMemPf2Series->AddPoint(date.m_dt, pf2Memory);
			pLeadsPf2Series->AddPoint(date.m_dt, pf2Leads);
		}
		if(pf1Memory > 0 || pf1Leads > 0)
		{
			pMemPf1Series->AddPoint(date.m_dt, pf1Memory);
			pLeadsPf1Series->AddPoint(date.m_dt, pf1Leads);
		}
		if(sfMemory > 0 || sfLeads > 0)
		{
			pMemSfSeries->AddPoint(date.m_dt, sfMemory);
			pLeadsSfSeries->AddPoint(date.m_dt, sfLeads);
		}
		if(sf2Memory > 0 || sf2Leads > 0)
		{
			pMemSf2Series->AddPoint(date.m_dt, sf2Memory);
			pLeadsSf2Series->AddPoint(date.m_dt, sf2Leads);
		}
		if(sr6Memory > 0 || sr6Leads > 0)
		{
			pMemSr6Series->AddPoint(date.m_dt, sr6Memory);
			pLeadsSr6Series->AddPoint(date.m_dt, sr6Leads);
		}
		if(tvMemory > 0 || tvLeads > 0)
		{
			pMemTvSeries->AddPoint(date.m_dt, tvMemory);
			pLeadsTvSeries->AddPoint(date.m_dt, tvLeads);
		}
		m_memoryChart.RefreshScreenAutoAxes();
		m_stats.emplace_back(allEngineStats);
	}
	Save();
}

void CEngineTrackerDlg::OnClickedWassup()
{
	pf1TotalLeads = 0;
	pf2TotalLeads = 0;
	sfTotalLeads = 0;
	sf2TotalLeads = 0;
	sr6TotalLeads = 0;
	tvTotalLeads = 0;
	httplib::Client prod1("https://prod.herolab.online");
	httplib::Client prod2("https://prod2.herolab.online");
	httplib::Client prod3("https://prod3.herolab.online");
	Wassup(prod1);
	Wassup(prod2);
	Wassup(prod3);
	pf1Total.Format("PF1: %u", pf1TotalLeads);
	pf2Total.Format("PF2: %u", pf2TotalLeads);
	sfTotal.Format("SF: %u", sfTotalLeads);
	sr6Total.Format("SR6: %u", sr6TotalLeads);
	tvTotal.Format("TV: %u", tvTotalLeads);
	sf2Total.Format("SF2: %u", sf2TotalLeads);
	UpdateData(FALSE);
}

void CEngineTrackerDlg::Save() const
{
	std::ofstream ofs("c:\\temp\\enginetracker");
	rapidjson::OStreamWrapper osw(ofs);
	rapidjson::Writer writer(osw);
	writer.StartArray();
	for(const auto& item : m_stats)
	{
		writer.StartArray();
		for(const auto& iter : item)
		{
			writer.StartObject();
			for(const auto& ai : iter)
			{
				writer.Key(ai.first.c_str());
				writer.Int64(ai.second);
			}
			writer.EndObject();
		}
		writer.EndArray();
	}
	writer.EndArray();
}

void CEngineTrackerDlg::Load()
{
	m_stats.clear();
	std::ifstream ifs("c:\\temp\\enginetracker");
	rapidjson::IStreamWrapper isw(ifs);
	rapidjson::Document doc;
	doc.ParseStream(isw);
	if(!doc.IsArray())
	{
		return;
	}
	for(const auto& all : doc.GetArray())
	{
		AllEngineStats allEngineStats;
		double pf2Memory = 0;
		double sfMemory = 0;
		double sf2Memory = 0;
		double sr6Memory = 0;
		double pf1Memory = 0;
		double pf2Leads = 0;
		double sfLeads = 0;
		double sf2Leads = 0;
		double sr6Leads = 0;
		double pf1Leads = 0;
		double tvMemory = 0;
		double tvLeads = 0;
		COleDateTime date;
		for(const auto& each : all.GetArray())
		{
			EngineStats stats;
			for(const auto& iter : each.GetObject())
			{
				stats.insert(std::make_pair(iter.name.GetString(), iter.value.GetInt64()));
			}
			switch(stats["gameId"])
			{
			case 1: // sf
				sfMemory = std::max(sfMemory, (double)stats["privateMemory"]);
				sfLeads = std::max(sfLeads, (double)stats["leadCount"]);
				break;
			case 3: // pf1
				pf1Memory = std::max(pf1Memory, (double)stats["privateMemory"]);
				pf1Leads = std::max(pf1Leads, (double)stats["leadCount"]);
				break;
			case 13: // pf2
				pf2Memory = std::max(pf2Memory, (double)stats["privateMemory"]);
				pf2Leads = std::max(pf2Leads, (double)stats["leadCount"]);
				break;
			case 15: // sr6
				sr6Memory = std::max(sr6Memory, (double)stats["privateMemory"]);
				sr6Leads = std::max(sr6Leads, (double)stats["leadCount"]);
				break;
			case 30: // tv
				tvMemory = std::max(tvMemory, (double)stats["privateMemory"]);
				tvLeads = std::max(tvLeads, (double)stats["leadCount"]);
				break;
			case 31: // sf2
				sf2Memory = std::max(sf2Memory, (double)stats["privateMemory"]);
				sf2Leads = std::max(sf2Leads, (double)stats["leadCount"]);
				break;
			}
			allEngineStats.emplace_back(stats);
			date = COleDateTime((time_t)stats["timestamp"]);
		}
		if(date.GetYear() > 2021)
		{
			while(m_stats.size() > m_maxStats)
			{
				m_stats.pop_front();
			}
			if(pf2Memory > 0 || pf2Leads > 0)
			{
				pMemPf2Series->AddPoint(date.m_dt, pf2Memory);
				pLeadsPf2Series->AddPoint(date.m_dt, pf2Leads);
			}
			if(pf1Memory > 0 || pf1Leads > 0)
			{
				pMemPf1Series->AddPoint(date.m_dt, pf1Memory);
				pLeadsPf1Series->AddPoint(date.m_dt, pf1Leads);
			}
			if(sfMemory > 0 || sfLeads > 0)
			{
				pMemSfSeries->AddPoint(date.m_dt, sfMemory);
				pLeadsSfSeries->AddPoint(date.m_dt, sfLeads);
			}
			if(sf2Memory > 0 || sf2Leads > 0)
			{
				pMemSf2Series->AddPoint(date.m_dt, sf2Memory);
				pLeadsSf2Series->AddPoint(date.m_dt, sf2Leads);
			}
			if(sr6Memory > 0 || sr6Leads > 0)
			{
				pMemSr6Series->AddPoint(date.m_dt, sr6Memory);
				pLeadsSr6Series->AddPoint(date.m_dt, sr6Leads);
			}
			if(tvMemory > 0 || tvLeads > 0)
			{
				pMemTvSeries->AddPoint(date.m_dt, tvMemory);
				pLeadsTvSeries->AddPoint(date.m_dt, tvLeads);
			}
			m_memoryChart.RefreshScreenAutoAxes();
			m_stats.emplace_back(allEngineStats);
		}
	}
	while(m_stats.size() > m_maxStats)
	{
		m_stats.pop_front();
	}
	m_memoryChart.RefreshScreenAutoAxes();
}

void CEngineTrackerDlg::OnCbnSelchangeFrequencyCombo()
{
	KillTimer(77);
	UpdateData(TRUE);
	UINT mils = 60000;  // initialize at 1 minute, just for convenience multiplying later
	switch(m_Frequency)
	{
	case 0:	// 15 minutes
		mils *= 15;
		break;
	case 1:	// 30 minutes
		mils *= 30;
		break;
	case 2:	// 1 hour
		mils *= 60;
		break;
	case 3:	// 2 hour
		mils *= 120;
		break;
	case 4:	// 4 hour
		mils *= 240;
		break;
	default:
		assert(false);
		break;
	}
	SetTimer(77, mils, nullptr);
}


void CEngineTrackerDlg::OnTimer(UINT_PTR nIDEvent)
{
	if(nIDEvent != 99)
	{
		CDialogEx::OnTimer(nIDEvent);
	}
	OnClickedWassup();
	OnCbnSelchangeFrequencyCombo();
}
