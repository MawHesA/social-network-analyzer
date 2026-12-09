export default function StatusBadge({ active, activeLabel, inactiveLabel }) {
  return <span className={`status-badge ${active ? 'is-active' : 'is-inactive'}`}><span aria-hidden="true" className="status-dot" />{active ? activeLabel : inactiveLabel}</span>
}
