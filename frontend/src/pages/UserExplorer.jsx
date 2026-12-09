import { useCallback, useEffect, useState } from 'react'
import UserSearch from '../components/common/UserSearch.jsx'
import { EmptyState, ErrorState, LoadingState } from '../components/common/StateMessage.jsx'
import { getUsers } from '../services/api.js'

const pageSize = 10
export default function UserExplorer() {
  const [offset, setOffset] = useState(0); const [data, setData] = useState(null); const [error, setError] = useState(''); const [loading, setLoading] = useState(true)
  const loadUsers = useCallback(async () => { setLoading(true); setError(''); try { setData(await getUsers(pageSize, offset)) } catch (requestError) { setError(requestError.message) } finally { setLoading(false) } }, [offset])
  useEffect(() => {
    const timer = setTimeout(loadUsers, 0)
    return () => clearTimeout(timer)
  }, [loadUsers])
  const users = data?.users || []; const currentPage = Math.floor(offset / pageSize) + 1
  return <><UserSearch /> <section className="panel table-panel"><div className="section-heading"><div><h2>Dataset users</h2><p>{data ? `${data.totalUsers.toLocaleString()} users, ordered by original numeric ID.` : 'Load a page of dataset records.'}</p></div><button type="button" className="button secondary" onClick={loadUsers} disabled={loading}>Refresh</button></div>{loading && <LoadingState />}{error && <ErrorState message={error} onRetry={loadUsers} />}{!loading && !error && users.length === 0 && <EmptyState message="No users are available at this page." />}{users.length > 0 && <><div className="table-scroll"><table><thead><tr><th>User ID</th><th>Friendship degree</th></tr></thead><tbody>{users.map((user) => <tr key={user.userId}><td className="monospace">{user.userId}</td><td>{user.friendCount}</td></tr>)}</tbody></table></div><div className="pagination"><span>Page {currentPage} · records {offset + 1}–{offset + users.length}</span><div><button type="button" className="button secondary" disabled={offset === 0 || loading} onClick={() => setOffset(Math.max(0, offset - pageSize))}>Previous</button><button type="button" className="button secondary" disabled={offset + pageSize >= data.totalUsers || loading} onClick={() => setOffset(offset + pageSize)}>Next</button></div></div></>}</section></>
}
