const { createApp } = Vue

const app = createApp({
    components: {
        AppHeader,
        MapView,
        FlightSidebar
    },
    data() {
        return {
            flights: [],
            loading: true,
            refreshing: false,
            refreshTrigger: 0,
            selectedFlight: null,
            layers: {
                actual:     true,
                optimal:    true,
                wind_drift: true
            }
        }
    },
    mounted() {
        this.loadFlights()
        setTimeout(() => {
            this.loadFlights()
            setInterval(() => this.loadFlights(), 60000)
        }, 10000)
    },
    methods: {
        loadFlights() {
            return fetch('/api/flights')
                .then(res => res.json())
                .then(data => {
                    const seen = new Set()
                    this.flights = data.features
                        .filter(f => f.properties.path_type === 'actual')
                        .map(f => ({
                            callsign:         f.properties.callsign,
                            ground_speed_kts: f.properties.ground_speed_kts,
                            altitude_ft:      f.properties.altitude_ft ?? 0,
                            heading_deg:      f.properties.heading_deg ?? 0
                        }))
                        .filter(f => {
                            if (seen.has(f.callsign)) return false
                            seen.add(f.callsign)
                            return true
                        })
                        .sort((a, b) => b.ground_speed_kts - a.ground_speed_kts)
                    this.loading = false
                })
                .catch(() => { this.loading = false })
        },
        refresh() {
            if (this.refreshing) return
            this.refreshing = true
            this.loadFlights().finally(() => {
                this.refreshTrigger++
                this.refreshing = false
            })
        },
        toggleLayer(key) {
            this.layers[key] = !this.layers[key]
        }
    }
})

app.mount('#app')