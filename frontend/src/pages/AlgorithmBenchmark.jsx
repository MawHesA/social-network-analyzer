import { useCallback, useMemo, useState } from 'react'
import BenchmarkChart from '../components/charts/BenchmarkChart.jsx'
import { EmptyState, ErrorState, LoadingState } from '../components/common/StateMessage.jsx'
import { useApiResource } from '../hooks/useApiResource.js'
import { getBenchmark, getStats } from '../services/api.js'

function inputError(value, maximum) {
  const sizes = value.split(',').map((size) => size.trim())
  if (!value.trim() || sizes.some((size) => !/^\d+$/.test(size))) return 'Enter one or more positive whole numbers, separated by commas.'
  if (sizes.some((size) => Number(size) < 1 || Number(size) > maximum)) return `Each input size must be between 1 and ${maximum.toLocaleString()}.`
  return ''
}

function validateConfiguredBenchmark(data) {
  if (!data || !Array.isArray(data.results) || data.results.length === 0) throw new Error('The benchmark API returned no results.')
  const valid = data.results.every((item) => item && item.iterative && item.recursive
    && typeof item.inputSize === 'number' && typeof item.target === 'number'
    && (item.searchStatus === 'successful' || item.searchStatus === 'unsuccessful')
    && typeof item.iterative.averageTime === 'number' && typeof item.recursive.averageTime === 'number'
    && item.iterative.averageTime >= 0 && item.recursive.averageTime >= 0)
  if (!valid) throw new Error('The connected backend returned an outdated or unexpected benchmark response. Rebuild and restart the backend, then try again.')
  return data
}

export default function AlgorithmBenchmark() {
  const { data: stats } = useApiResource(useCallback(() => getStats(), []))
  const [sizes, setSizes] = useState(''); const [target, setTarget] = useState('')
  const [result, setResult] = useState(null); const [error, setError] = useState(''); const [running, setRunning] = useState(false)
  const maximum = stats?.totalUsers || 0
  const results = useMemo(() => [...(result?.results || [])].sort((a, b) => a.inputSize - b.inputSize), [result])
  const changed = result && (sizes !== result.sizes || target !== result.targetText)
  const chartItems = results.map((item) => ({ inputSize: item.inputSize, iterativeAverageNanoseconds: item.iterative.averageTime, recursiveAverageNanoseconds: item.recursive.averageTime }))
  const detailRows = results.flatMap((item) => [
    { key: `${item.inputSize}-${item.target}-iterative`, inputSize: item.inputSize, target: item.target, status: item.searchStatus, algorithm: 'Iterative Binary Search', averageTime: item.iterative.averageTime },
    { key: `${item.inputSize}-${item.target}-recursive`, inputSize: item.inputSize, target: item.target, status: item.searchStatus, algorithm: 'Recursive Binary Search', averageTime: item.recursive.averageTime },
  ])

  async function submit(event) {
    event.preventDefault(); const validation = inputError(sizes, maximum)
    if (validation) { setError(validation); return }
    if (!/^-?\d+$/.test(target.trim())) { setError('Search Target must be a whole-number User ID.'); return }
    setRunning(true); setError('')
    try { const data = await getBenchmark(sizes.split(',').map((size) => size.trim()).join(','), target.trim()); setResult({ ...validateConfiguredBenchmark(data), sizes, targetText: target }) } catch (requestError) { setError(requestError.message) } finally { setRunning(false) }
  }

  return <>
    <section className="overview"><div><p className="eyebrow">User-configured experiment</p><h2>Algorithm Performance Benchmark</h2><p>Choose a sorted subset size and one exact target for both Binary Search implementations.</p></div></section>
    <section className="stat-grid"><div className="stat"><span>Total users</span><strong>{stats?.totalUsers?.toLocaleString() || '—'}</strong><small>Loaded sorted User IDs</small></div><div className="stat"><span>Friendship edges</span><strong>{stats?.totalFriendshipEdges?.toLocaleString() || '—'}</strong><small>Dataset connections</small></div><div className="stat"><span>Maximum input size</span><strong>{maximum.toLocaleString() || '—'}</strong><small>Actual loaded user count</small></div></section>
    <section className="panel benchmark-form-panel"><div className="section-heading"><div><h2>Configure experiment</h2><p>Both algorithms use the same first n sorted User IDs and target.</p></div></div><form className="benchmark-form" onSubmit={submit}><div><label htmlFor="benchmark-sizes">Input Size (n)</label><input id="benchmark-sizes" value={sizes} onChange={(event) => setSizes(event.target.value)} inputMode="numeric" placeholder="e.g. 50 or 10, 50, 100" /><p>How many User IDs to use. Maximum: {maximum.toLocaleString() || 'loading'}.</p></div><div><label htmlFor="benchmark-target">Search Target (User ID)</label><input id="benchmark-target" value={target} onChange={(event) => setTarget(event.target.value)} inputMode="numeric" placeholder="e.g. 25" /><p>The exact User ID both algorithms attempt to find.</p></div><button className="button primary" type="submit" disabled={running || !maximum}>{running ? 'Running Benchmark…' : 'Run Benchmark'}</button></form>{error && <ErrorState message={error} />}</section>
    <section className="note"><h2>Benchmark methodology</h2><p>The backend reuses the loaded dataset, selects the first n sorted IDs outside timing, warms up both searches, then averages 1,000 repetitions in nanoseconds. Repeated results are retained with a checksum and execution order alternates by input size.</p></section>
    {running && <LoadingState label="Running both Binary Search implementations…" />}{changed && <section className="state-message">Visible results belong to the previous experiment. Run Benchmark to apply the changed inputs.</section>}{!running && !result && <EmptyState message="Enter an input size and User ID, then run a benchmark to view measured results." />}
    {results.length > 0 && <><section className="panel"><h2>Experiment configuration</h2><p>Sizes tested: {result.sizes} · Target: {result.target} · {result.repetitions.toLocaleString()} repetitions · {result.unit}</p><p>Search status: {results.map((item) => `${item.inputSize}: ${item.searchStatus}`).join(' · ')}</p></section><section className="panel chart-panel"><div className="section-heading"><div><h2>Binary Search Performance Comparison</h2><p>X-axis: Input Size (n) · Y-axis: Average Execution Time (nanoseconds)</p></div></div><BenchmarkChart items={chartItems} /></section><section className="panel table-panel"><h2>Detailed results</h2><div className="table-scroll"><table><thead><tr><th>Input Size (n)</th><th>Search Target</th><th>Algorithm</th><th>Search Status</th><th>Average Time (ns)</th></tr></thead><tbody>{detailRows.map((row) => <tr key={row.key}><td>{row.inputSize}</td><td>{row.target}</td><td>{row.algorithm}</td><td>{row.status}</td><td>{row.averageTime}</td></tr>)}</tbody></table></div></section><section className="panel"><h2>Performance summary</h2>{results.map((item) => { const percent = item.recursive.averageTime ? ((item.recursive.averageTime - item.iterative.averageTime) / item.recursive.averageTime) * 100 : null; const faster = item.fasterAlgorithm === 'equal' ? 'Both implementations measured equally.' : `${item.fasterAlgorithm[0].toUpperCase()}${item.fasterAlgorithm.slice(1)} Binary Search was faster.`; return <p key={item.inputSize}>With input size {item.inputSize} and target User ID {item.target}, the search was {item.searchStatus}. Iterative averaged {item.iterative.averageTime} ns and recursive averaged {item.recursive.averageTime} ns. {faster} {percent === null ? 'Percentage difference is unavailable because the recursive measurement was zero.' : `Difference: ${percent.toFixed(2)}%.`}</p> })}<p>Both implementations are O(log n). Measured time can differ due to implementation and system conditions; repeated measurements improve stability but one target does not represent every possible target position.</p></section></>}
  </>
}
