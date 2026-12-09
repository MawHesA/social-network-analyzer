import { useCallback, useEffect, useState } from 'react'

export function useApiResource(request) {
  const [data, setData] = useState(null)
  const [error, setError] = useState('')
  const [loading, setLoading] = useState(true)
  const reload = useCallback(async () => {
    setLoading(true); setError('')
    try { setData(await request()) } catch (requestError) { setError(requestError.message) } finally { setLoading(false) }
  }, [request])
  useEffect(() => {
    const timer = setTimeout(reload, 0)
    return () => clearTimeout(timer)
  }, [reload])
  return { data, error, loading, reload }
}
