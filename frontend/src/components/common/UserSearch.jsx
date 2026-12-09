import { useState } from 'react'
import { searchUser } from '../../services/api.js'
import { ErrorState, LoadingState } from './StateMessage.jsx'

export default function UserSearch({ title = 'Search a user ID' }) {
  const [userId, setUserId] = useState('')
  const [result, setResult] = useState(null)
  const [error, setError] = useState('')
  const [loading, setLoading] = useState(false)
  async function submit(event) {
    event.preventDefault()
    if (!/^-?\d+$/.test(userId.trim())) { setError('Enter a numeric User ID.'); setResult(null); return }
    setLoading(true); setError(''); setResult(null)
    try { setResult(await searchUser(userId.trim())) } catch (requestError) { setError(requestError.message) } finally { setLoading(false) }
  }
  function clear() { setUserId(''); setResult(null); setError('') }
  return <section className="panel search-panel"><div className="section-heading"><div><h2>{title}</h2><p>User IDs are numeric values from the loaded dataset.</p></div></div><form className="search-form" onSubmit={submit}><label htmlFor={`user-id-${title.replaceAll(' ', '-')}`}>User ID</label><div className="search-controls"><input id={`user-id-${title.replaceAll(' ', '-')}`} value={userId} onChange={(event) => setUserId(event.target.value)} inputMode="numeric" placeholder="e.g. 0" /><button className="button primary" type="submit" disabled={loading}>{loading ? 'Searching…' : 'Search'}</button><button className="button secondary" type="button" onClick={clear}>Clear</button></div></form>{loading && <LoadingState label="Running both Binary Search implementations…" />}{error && <ErrorState message={error} />}{result && <div className="search-result"><div><span className={`result-label ${result.found ? 'found' : 'not-found'}`}>{result.found ? 'Found' : 'Not found'}</span><strong className="monospace">User ID {result.userId}</strong>{result.found && <p>Friendship degree: <b>{result.friendCount}</b></p>}</div><dl className="timing-list"><div><dt>Iterative</dt><dd>{result.iterativeNanoseconds} ns</dd></div><div><dt>Recursive</dt><dd>{result.recursiveNanoseconds} ns</dd></div></dl></div>}</section>
}
