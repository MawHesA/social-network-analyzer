import UserSearch from '../components/common/UserSearch.jsx'

const iterativeCode = `low = 0, high = n - 1
while low ≤ high
  mid = (low + high) / 2
  if ids[mid] == target: return mid
  if ids[mid] < target: low = mid + 1
  else: high = mid - 1
return -1`
const recursiveCode = `search(ids, low, high, target)
  if low > high: return -1
  mid = (low + high) / 2
  if ids[mid] == target: return mid
  if ids[mid] < target
    return search(ids, mid + 1, high, target)
  return search(ids, low, mid - 1, target)`

export default function AlgorithmComparison() {
  return <><section className="content-grid algorithm-grid"><article className="panel algorithm-panel"><p className="eyebrow">Implementation A</p><h2>Iterative Binary Search</h2><p>Uses a loop to repeatedly narrow the sorted search range. It stops when the target is found or the range becomes empty.</p><pre><code>{iterativeCode}</code></pre><dl className="complexity"><div><dt>Best</dt><dd>O(1)</dd></div><div><dt>Average</dt><dd>O(log n)</dd></div><div><dt>Worst</dt><dd>O(log n)</dd></div><div><dt>Auxiliary space</dt><dd>O(1)</dd></div></dl></article><article className="panel algorithm-panel"><p className="eyebrow">Implementation B</p><h2>Recursive Binary Search</h2><p>Calls the same function with half of the remaining sorted range. The base case stops when no range remains.</p><pre><code>{recursiveCode}</code></pre><dl className="complexity"><div><dt>Best</dt><dd>O(1)</dd></div><div><dt>Average</dt><dd>O(log n)</dd></div><div><dt>Worst</dt><dd>O(log n)</dd></div><div><dt>Auxiliary space</dt><dd>O(log n)</dd></div></dl></article></section><section className="panel comparison-table"><h2>Complexity comparison</h2><div className="table-scroll"><table><thead><tr><th>Attribute</th><th>Iterative</th><th>Recursive</th></tr></thead><tbody><tr><td>Approach</td><td>Loop</td><td>Recursion</td></tr><tr><td>Best case</td><td>O(1)</td><td>O(1)</td></tr><tr><td>Average case</td><td>O(log n)</td><td>O(log n)</td></tr><tr><td>Worst case</td><td>O(log n)</td><td>O(log n)</td></tr><tr><td>Auxiliary space</td><td>O(1)</td><td>O(log n)</td></tr></tbody></table></div></section><UserSearch title="Compare one User ID" /></>
}
