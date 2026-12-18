import axios from 'axios'

const api = axios.create({ baseURL: import.meta.env.VITE_API_URL || 'http://localhost:8080/api', timeout: 10000 })

function toApiError(error) {
  return new Error(error.response?.data?.error || error.message || 'Request failed.')
}

async function get(path, options) {
  try {
    return (await api.get(path, options)).data
  } catch (error) {
    throw toApiError(error)
  }
}

export const getHealth = () => get('/health')
export const getStats = () => get('/stats')
export const getUsers = (limit, offset) => get('/users', { params: { limit, offset } })
export const searchUser = (userId) => get('/users/search', { params: { id: userId } })
export const getBenchmark = (inputSizes, target, repetitions) => {
  if (inputSizes === undefined) return get('/benchmark')
  return get('/benchmark', { params: { inputSizes, target, ...(repetitions ? { repetitions } : {}) } })
}
export default api
