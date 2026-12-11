import express from 'express'
import multer from 'multer'
import cors from 'cors'
import fs from 'fs'
import path from 'path'
import { fileURLToPath } from 'url'

const __dirname = path.dirname(fileURLToPath(import.meta.url))
const app = express()
const PORT = process.env.PORT || 3000

app.use(cors())
app.use((req, res, next) => {
  res.setHeader('Sonolus-Version', '1.1.0')
  next()
})
app.use(express.json())
app.use(express.urlencoded({ extended: true }))
app.use('/uploads', express.static(path.join(__dirname, 'uploads')))

if (!fs.existsSync('uploads')) fs.mkdirSync('uploads')
if (!fs.existsSync('data')) fs.mkdirSync('data')

let LEVELS_FILE = 'data/levels.json'
if (!fs.existsSync(LEVELS_FILE)) fs.writeFileSync(LEVELS_FILE, '[]')
const getLevels = () => JSON.parse(fs.readFileSync(LEVELS_FILE, 'utf-8'))
const saveLevels = (l) => fs.writeFileSync(LEVELS_FILE, JSON.stringify(l, null, 2))

const upload = multer({ dest: 'uploads/' })

const PHIGROS_ENGINE = {
  name: 'phigros',
  title: 'Phigros',
  subtitle: 'Sonolus Phigros Engine',
  author: 'LittleYang0531#84718',
  version: 2,
  description: 'A recreation of Phigros engine in Sonolus.\nVersion: 2.0.0_20250604_beta\n\nGithub Repository\nhttps://github.com/SonolusHaniwa/sonolus-phigros-engine',
  skin: 'phistore',
  background: 'phigros-0',
  effect: 'phistore',
  particle: 'phigros',
  thumbnail: { hash: '', url: 'https://raw.githubusercontent.com/SonolusHaniwa/sonolus-phigros-engine/main/thumbnail.png' },
  playData: { hash: '', url: 'https://raw.githubusercontent.com/SonolusHaniwa/sonolus-phigros-engine/main/playData' },
  watchData: { hash: '', url: 'https://raw.githubusercontent.com/SonolusHaniwa/sonolus-phigros-engine/main/watchData' },
  previewData: { hash: '', url: 'https://raw.githubusercontent.com/SonolusHaniwa/sonolus-phigros-engine/main/previewData' },
  tutorialData: { hash: '', url: 'https://raw.githubusercontent.com/SonolusHaniwa/sonolus-phigros-engine/main/tutorialData' },
  configuration: { hash: '', url: 'https://raw.githubusercontent.com/SonolusHaniwa/sonolus-phigros-engine/main/configuration' }
}

const PHISTORE_SKIN = { name: 'phistore', title: 'PhiStore', subtitle: 'PhiStore Default Skin', author: 'LittleYang0531#84718', description: 'Version: 1.2.0' }
const PHISTORE_EFFECT = { name: 'phistore', title: 'PhiStore', subtitle: 'PhiStore Default SFX', author: 'LittleYang0531#84718', description: 'Version: 1.2.0' }

app.get('/sonolus/info', (req, res) => {
  res.json({
    title: 'Phigros Chart',
    description: 'Server Phigros Sonolus - Phigros Chart. Upload langsung dari web!',
    banner: { hash: '', url: '' },
    buttons: [{ type: 'sonolus', title: 'Phigros Chart' }],
    forms: [{
      type: 'search',
      title: 'Cari Lagu',
      requireConfirmation: false,
      options: [
        { query: 'title', name: 'Judul Lagu', type: 'text', placeholder: 'Ketik judul...', required: false },
        { query: 'author', name: 'Author', type: 'text', placeholder: 'Nama author...', required: false }
      ]
    }]
  })
})

app.get('/sonolus/levels/list', (req, res) => {
  const levels = getLevels()
  const search = (req.query.title || '').toLowerCase()
  const filtered = search ? levels.filter(l => l.title.toLowerCase().includes(search)) : levels
  res.json({
    pageCount: 1,
    items: filtered.map(l => ({
      name: l.name,
      title: l.title,
      artists: l.artists,
      author: l.author,
      rating: l.rating,
      engine: PHIGROS_ENGINE,
      useSkin: { name: 'phistore' },
      useBackground: { name: 'phigros-0' },
      useEffect: { name: 'phistore' },
      useParticle: { name: 'phigros' },
      cover: { hash: '', url: `${req.protocol}://${req.get('host')}/uploads/${l.cover}` },
      bgm: { hash: '', url: `${req.protocol}://${req.get('host')}/uploads/${l.bgm}` },
      data: { hash: '', url: `${req.protocol}://${req.get('host')}/uploads/${l.data}` }
    }))
  })
})

app.get('/sonolus/levels/info', (req, res) => res.json({ searches: [] }))
app.get('/sonolus/engines/list', (req, res) => res.json({ pageCount: 1, items: [PHIGROS_ENGINE] }))
app.get('/sonolus/skins/list', (req, res) => res.json({ pageCount: 1, items: [PHISTORE_SKIN] }))
app.get('/sonolus/effects/list', (req, res) => res.json({ pageCount: 1, items: [PHISTORE_EFFECT] }))
app.get('/sonolus/backgrounds/list', (req, res) => res.json({ pageCount: 1, items: [] }))
app.get('/sonolus/particles/list', (req, res) => res.json({ pageCount: 1, items: [] }))
app.get('/sonolus/playlists/list', (req, res) => res.json({ pageCount: 1, items: [] }))

app.get('/', (req, res) => {
  const levels = getLevels()
  res.send(`
  <!DOCTYPE html><html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
  <title>Phigros Chart - Sonolus Phigros</title>
  <style>body{font-family:sans-serif;background:#111;color:#fff;padding:20px;max-width:600px;margin:auto}input{width:100%;padding:12px;margin:8px 0;border-radius:10px;border:0}button{width:100%;padding:14px;background:#8e6ff7;color:#fff;border:0;border-radius:10px;font-size:16px}.card{background:#222;padding:15px;border-radius:12px;margin:10px 0}</style>
  </head><body>
  <h1>🎵 Phigros Chart</h1><p>Server Phigros Sonolus - Kayak Next SEKAI</p><p>Engine: Phigros 2.0.0 by LittleYang0531 | Skin: PhiStore</p>
  <h2>Buat Level Baru</h2>
  <form action="/upload" method="post" enctype="multipart/form-data">
    <label>Judul Lagu</label><input name="title" required placeholder="Judul Lagu">
    <label>Artis</label><input name="artists" required placeholder="Nama Artis">
    <label>Author / Kamu</label><input name="author" required placeholder="Nama Kamu">
    <label>Rating / Level (1-16)</label><input name="rating" type="number" value="10" required>
    <label>File Lagu MP3</label><input name="bgm" type="file" accept=".mp3" required>
    <label>Thumbnail PNG</label><input name="cover" type="file" accept=".png,.jpg" required>
    <label>File Chart .phi / .json</label><input name="data" type="file" required>
    <button type="submit">Upload & Publish Langsung!</button>
  </form>
  <h2>Lagu Yang Udah Ada (${levels.length})</h2>
  ${levels.map(l => `<div class="card"><b>${l.title}</b><br>${l.artists} - by ${l.author} | Lv ${l.rating}</div>`).join('') || '<p>Belum ada lagu, upload yang pertama!</p>'}
  </body></html>`)
})

app.post('/upload', upload.fields([{ name: 'bgm' }, { name: 'cover' }, { name: 'data' }]), (req, res) => {
  try {
    const levels = getLevels()
    const name = 'phigros-' + Date.now()
    const newLevel = {
      name,
      title: req.body.title,
      artists: req.body.artists,
      author: req.body.author,
      rating: Number(req.body.rating),
      cover: req.files.cover[0].filename,
      bgm: req.files.bgm[0].filename,
      data: req.files.data[0].filename,
    }
    levels.push(newLevel)
    saveLevels(levels)
    res.send(`<h1>Berhasil!</h1><p>Lagu <b>${newLevel.title}</b> udah ke-publish di Phigros Chart!</p><a href="/">Balik</a>`)
  } catch (e) {
    res.status(500).send('Gagal upload: ' + e.message)
  }
})

app.listen(PORT, () => console.log('Phigros Chart jalan di port ' + PORT))
