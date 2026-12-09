export function LoadingState({ label = 'Loading data…' }) { return <p className="state-message" role="status">{label}</p> }
export function ErrorState({ message, onRetry }) { return <div className="state-message error-state" role="alert"><p>{message}</p>{onRetry && <button type="button" className="button secondary" onClick={onRetry}>Try again</button>}</div> }
export function EmptyState({ message }) { return <p className="state-message">{message}</p> }
