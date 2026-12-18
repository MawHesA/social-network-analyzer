import { NavLink } from 'react-router-dom'

const items = [['/', 'Dashboard', '▦'], ['/users', 'User Explorer', '⌕'], ['/comparison', 'Algorithm Comparison', '⇄'], ['/performance', 'Performance Analysis', '⌁'], ['/about', 'About Project', 'i']]

export default function Sidebar({ isOpen, onNavigate }) {
  return <aside className={`sidebar ${isOpen ? 'is-open' : ''}`}><NavLink to="/" className="brand" end onClick={onNavigate}><span className="brand-mark">S</span><span>Social Network<br />Analyzer</span></NavLink><nav className="sidebar-nav" aria-label="Application navigation">{items.map(([to, label, icon]) => <NavLink key={to} to={to} end={to === '/'} onClick={onNavigate}><span className="nav-icon" aria-hidden="true">{icon}</span>{label}</NavLink>)}<NavLink to="/benchmark" onClick={onNavigate}><span className="nav-icon" aria-hidden="true">B</span>Algorithm Benchmark</NavLink></nav></aside>
}
