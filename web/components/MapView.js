const MapView = {
    name: 'MapView',
    props: {
        flights: Array,
        layers: Object,
        selected: String,
        refreshTrigger: Number
    },
    emits: ['flight-select'],
    template: `<div id="map"></div>`,
    data() {
        return {
            map: null,
            geojsonLayer: null,
            iconLayer: null,
            rawData: null,
            zooming: false,
            pendingRender: undefined
        }
    },
    mounted() {
        this.map = L.map('map', { zoomControl: false }).setView([39.5, -98.35], 4)

        L.tileLayer('https://{s}.basemaps.cartocdn.com/dark_nolabels/{z}/{x}/{y}{r}.png', {
            attribution: '© OpenStreetMap © CARTO'
        }).addTo(this.map)

        L.control.zoom({ position: 'bottomright' }).addTo(this.map)

        this.map.on('zoomstart', () => { this.zooming = true })
        this.map.on('zoomend', () => {
            this.zooming = false
            if (this.pendingRender !== undefined) {
                this.renderAll(this.pendingRender)
                this.pendingRender = undefined
            }
        })

        this.loadGeoJSON()
        setTimeout(() => {
            this.loadGeoJSON()
            setInterval(() => this.loadGeoJSON(), 60000)
        }, 10000)
    },
    watch: {
        layers: {
            deep: true,
            handler() { this.updateVisibility() }
        },
        selected(callsign) {
            this.renderAll(callsign)
        },
        refreshTrigger() {
            this.loadGeoJSON()
        }
    },
    methods: {
        loadGeoJSON() {
            fetch('/api/flights')
                .then(res => res.json())
                .then(data => {
                    this.rawData = data
                    this.renderAll(this.selected)
                })
                .catch(() => console.warn('Could not load /api/flights'))
        },

        renderAll(selectedCallsign) {
            if (!this.rawData) return

            if (this.zooming) {
                this.pendingRender = selectedCallsign
                return
            }

            if (this.geojsonLayer) { this.map.removeLayer(this.geojsonLayer); this.geojsonLayer = null }
            if (this.iconLayer) this.map.removeLayer(this.iconLayer)

            const data = this.rawData

            // Only render paths when a flight is selected
            if (selectedCallsign) {
                const filtered = { ...data, features: data.features.filter(f => f.properties.callsign === selectedCallsign) }
                this.geojsonLayer = L.geoJSON(filtered, {
                    style: feature => ({
                        color: feature.properties.color || '#fff',
                        weight: 2,
                        opacity: 0.75
                    }),
                    pointToLayer: () => null,
                    filter: feature => feature.geometry.type === 'LineString',
                    onEachFeature: (feature, layer) => {
                        const p = feature.properties
                        layer.bindPopup(`
                            <div class="popup">
                                <div class="popup-call">${p.callsign || 'N/A'}</div>
                                <div class="popup-row"><span>Type</span><span>${p.path_type}</span></div>
                                <div class="popup-row"><span>Speed</span><span>${p.ground_speed_kts?.toFixed(0)} kts</span></div>
                                <div class="popup-row"><span>Alt</span><span>${p.altitude_ft?.toFixed(0) ?? '—'} ft</span></div>
                                <div class="popup-row"><span>Deviation</span><span>${p.deviation_nm?.toFixed(1)} NM</span></div>
                            </div>
                        `)
                    }
                }).addTo(this.map)
            }

            // Plane icons — cap at 500 fastest when nothing selected, only selected flight otherwise
            const iconFeatures = data.features
                .filter(f =>
                    f.properties.path_type === 'actual' &&
                    (!selectedCallsign || f.properties.callsign === selectedCallsign)
                )
                .sort((a, b) => (b.properties.ground_speed_kts ?? 0) - (a.properties.ground_speed_kts ?? 0))
                .slice(0, selectedCallsign ? undefined : 500)

            this.iconLayer = L.layerGroup()

            iconFeatures.forEach(f => {
                const coords = f.geometry.coordinates
                const last = coords[coords.length - 1]
                const heading = f.properties.heading_deg ?? 0
                const latlng = [last[1], last[0]]

                const icon = L.divIcon({
                    className: '',
                    html: `<div class="plane-icon ${selectedCallsign === f.properties.callsign ? 'plane-selected' : ''}" style="transform: rotate(${heading}deg)">
                        <svg viewBox="0 0 24 24" width="16" height="16" fill="currentColor">
                            <path d="M21 16v-2l-8-5V3.5A1.5 1.5 0 0 0 11.5 2A1.5 1.5 0 0 0 10 3.5V9l-8 5v2l8-2.5V19l-2 1.5V22l3.5-1 3.5 1v-1.5L13 19v-5.5z"/>
                        </svg>
                    </div>`,
                    iconSize: [16, 16],
                    iconAnchor: [8, 8]
                })

                const marker = L.marker(latlng, { icon })
                marker.on('click', () => this.$emit('flight-select', f.properties.callsign))
                this.iconLayer.addLayer(marker)
            })

            this.iconLayer.addTo(this.map)
            this.updateVisibility()
        },

        updateVisibility() {
            if (!this.geojsonLayer) return
            this.geojsonLayer.eachLayer(layer => {
                const type = layer.feature?.properties?.path_type
                if (!type) return
                const el = layer.getElement?.()
                if (el) el.style.display = this.layers[type] ? '' : 'none'
            })
        }
    }
}

const mapStyle = document.createElement('style')
mapStyle.textContent = `
    #map {
        flex: 1;
        height: 100%;
        background: var(--bg);
    }

    .plane-icon {
        color: #38bdf8;
        display: flex;
        align-items: center;
        justify-content: center;
        filter: drop-shadow(0 0 3px rgba(56,189,248,0.6));
    }

    .plane-selected {
        color: #ffffff;
        filter: drop-shadow(0 0 6px rgba(255,255,255,0.9));
        animation: pulse-plane 1.2s ease-in-out infinite;
    }

    @keyframes pulse-plane {
        0%, 100% { filter: drop-shadow(0 0 4px rgba(255,255,255,0.6)); }
        50%       { filter: drop-shadow(0 0 12px rgba(255,255,255,1)); }
    }

    .leaflet-popup-content-wrapper {
        background: var(--surface);
        border: 1px solid var(--border);
        border-radius: 6px;
        box-shadow: 0 8px 24px rgba(0,0,0,0.4);
        color: var(--text);
        padding: 0;
    }

    .leaflet-popup-content { margin: 0; }
    .leaflet-popup-tip { background: var(--surface); }

    .popup {
        padding: 12px 16px;
        min-width: 160px;
    }

    .popup-call {
        font-family: var(--mono);
        font-size: 13px;
        font-weight: 700;
        color: var(--accent);
        margin-bottom: 8px;
    }

    .popup-row {
        display: flex;
        justify-content: space-between;
        font-size: 12px;
        padding: 3px 0;
        border-top: 1px solid var(--border);
        color: var(--subtext);
    }

    .popup-row span:last-child {
        color: var(--text);
        font-family: var(--mono);
        font-size: 11px;
    }
`
document.head.appendChild(mapStyle)