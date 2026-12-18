import { Navigate, Route, Routes } from 'react-router-dom'
import AppShell from './components/layout/AppShell.jsx'
import AboutProject from './pages/AboutProject.jsx'
import AlgorithmComparison from './pages/AlgorithmComparison.jsx'
import AlgorithmBenchmark from './pages/AlgorithmBenchmark.jsx'
import Dashboard from './pages/Dashboard.jsx'
import PerformanceAnalysis from './pages/PerformanceAnalysis.jsx'
import UserExplorer from './pages/UserExplorer.jsx'

function App() {
  return <AppShell><Routes><Route path="/" element={<Dashboard />} /><Route path="/users" element={<UserExplorer />} /><Route path="/comparison" element={<AlgorithmComparison />} /><Route path="/benchmark" element={<AlgorithmBenchmark />} /><Route path="/performance" element={<PerformanceAnalysis />} /><Route path="/about" element={<AboutProject />} /><Route path="*" element={<Navigate to="/" replace />} /></Routes></AppShell>
}
export default App
