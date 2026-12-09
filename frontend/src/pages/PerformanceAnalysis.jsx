import { useCallback } from 'react'
import BenchmarkChart from '../components/charts/BenchmarkChart.jsx'
import { EmptyState, ErrorState, LoadingState } from '../components/common/StateMessage.jsx'
import { useApiResource } from '../hooks/useApiResource.js'
import { getBenchmark } from '../services/api.js'

export default function PerformanceAnalysis() {
  const requestBenchmark = useCallback(() => getBenchmark(), [])
  const { data, error, loading, reload } = useApiResource(requestBenchmark)
  const results = data?.results || []
  return <><section className="overview"><div><p className="eyebrow">Empirical measurements</p><h2>Search execution time</h2><p>Each value is an actual backend measurement. Dataset loading and Insertion Sort are completed before timing begins; both implementations use equivalent input sizes and targets.</p></div><button type="button" className="button secondary" onClick={reload} disabled={loading}>Refresh measurements</button></section>{loading && <LoadingState label="Running the backend benchmark…" />}{error && <ErrorState message={error} onRetry={reload} />}{!loading && !error && results.length === 0 && <EmptyState message="No benchmark measurements are available from the backend." />}{results.length > 0 && <><section className="panel chart-panel"><div className="section-heading"><div><h2>Average search time</h2><p>Measurement unit: {data.unit}</p></div></div><BenchmarkChart items={results} /></section><section className="panel table-panel"><h2>Benchmark results</h2><div className="table-scroll"><table><thead><tr><th>Input size (n)</th><th>Iterative average</th><th>Recursive average</th></tr></thead><tbody>{results.map((item) => <tr key={item.inputSize}><td className="monospace">{item.inputSize}</td><td>{item.iterativeAverageNanoseconds} {data.unit}</td><td>{item.recursiveAverageNanoseconds} {data.unit}</td></tr>)}</tbody></table></div></section><section className="note"><h2>How to read these results</h2><p>Both implementations have O(log n) average and worst-case time complexity because each comparison halves the search range. The measured values may differ because of function-call overhead, compiler optimization, hardware, and timer noise. The recursive version also uses O(log n) call-stack space, while the iterative version uses O(1) auxiliary space.</p></section></>}</>
}
