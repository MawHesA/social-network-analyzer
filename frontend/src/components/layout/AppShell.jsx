import { useEffect, useState } from 'react'
import { useLocation } from 'react-router-dom'
import { getHealth } from '../../services/api.js'
import StatusBadge from '../common/StatusBadge.jsx'
import Sidebar from '../navigation/Sidebar.jsx'

const pageTitles = { '/': ['Dashboard', 'Dataset overview'], '/users': ['User Explorer', 'Search and inspect numeric user IDs'], '/comparison': ['Algorithm Comparison', 'Iterative and recursive Binary Search'], '/benchmark': ['Algorithm Performance Benchmark', 'Configure and compare Binary Search measurements'], '/performance': ['Performance Analysis', 'Measured search performance'], '/about': ['About Project', 'Academic project information'] }

export default function AppShell({ children }) {
  const location = useLocation()
  const [menuOpen, setMenuOpen] = useState(false)
  const [health, setHealth] = useState(null)
  const [backendOnline, setBackendOnline] = useState(false)
  const [loadingHealth, setLoadingHealth] = useState(true)
  const [title, subtitle] = pageTitles[location.pathname] || pageTitles['/']
  useEffect(() => {
    let active = true
    async function checkHealth() {
      setLoadingHealth(true)
      try { const response = await getHealth(); if (active) { setHealth(response); setBackendOnline(true) } } catch { if (active) { setHealth(null); setBackendOnline(false) } } finally { if (active) setLoadingHealth(false) }
    }
    checkHealth(); return () => { active = false }
  }, [location.pathname])
  return <div className="app-shell"><Sidebar isOpen={menuOpen} onNavigate={() => setMenuOpen(false)} />{menuOpen && <button type="button" className="nav-backdrop" aria-label="Close navigation" onClick={() => setMenuOpen(false)} />}<div className="app-content"><header className="topbar"><button type="button" className="menu-button" aria-label="Open navigation" onClick={() => setMenuOpen(true)}>☰</button><div className="page-heading"><p className="breadcrumb">Social Network Analyzer <span>/</span> {title}</p><h1>{title}</h1><p>{subtitle}</p></div><div className="connection-status" aria-label="Backend and dataset status"><StatusBadge active={!loadingHealth && backendOnline} activeLabel="Backend connected" inactiveLabel={loadingHealth ? 'Checking backend' : 'Backend unavailable'} /><StatusBadge active={health?.datasetLoaded} activeLabel="Dataset loaded" inactiveLabel="Dataset unavailable" /></div></header><div className="page-content">{children}</div><footer>Social Network Analyzer · Analysis of Algorithm Complexity · Dataset: Stanford SNAP Facebook Ego Network</footer></div></div>
}
