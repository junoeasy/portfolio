<script>
import { computed, h, nextTick, onBeforeUnmount, onMounted, ref, watch } from 'vue'
import { RouterLink, RouterView, useRoute, useRouter } from 'vue-router'
import { projects, stack } from './data.js'
import './App.css'

function renderEmphasisNodes(text) {
  if (typeof text !== 'string') return text
  const codeParts = text.split(/(`[^`]+`)/g).filter(Boolean)

  return codeParts.flatMap((codePart, codeIndex) => {
    const isCode = codePart.startsWith('`') && codePart.endsWith('`')
    if (isCode) {
      return h('code', { class: 'inline-code', key: `code-${codeIndex}` }, codePart.slice(1, -1))
    }

    const parts = codePart.split(/(\*\*[\s\S]+?\*\*)/g).filter(Boolean)
    return parts.map((part, index) => {
      const isStrong = part.startsWith('**') && part.endsWith('**')
      if (!isStrong) return h('span', { key: `text-${codeIndex}-${index}` }, part)
      return h('strong', { class: 'text-emphasis', key: `strong-${codeIndex}-${index}` }, part.slice(2, -2))
    })
  })
}

const EmphasisText = {
  props: {
    text: {
      type: String,
      required: true,
    },
  },
  render() {
    return h('span', renderEmphasisNodes(this.text))
  },
}

const TopNav = {
  components: { RouterLink },
  props: {
    showContact: {
      type: Boolean,
      default: false,
    },
  },
  methods: {
    moveToContact() {
      const el = document.getElementById('contact')
      if (el) el.scrollIntoView({ behavior: 'smooth', block: 'start' })
    },
  },
  template: `
    <header class="topnav glass">
      <RouterLink class="brand" to="/home/">Junho Son</RouterLink>
      <nav>
        <RouterLink to="/home/">Home</RouterLink>
        <button v-if="showContact" type="button" class="nav-plain-btn" @click="moveToContact">
          Contact
        </button>
      </nav>
    </header>
  `,
}

export const HomePage = {
  components: { EmphasisText, RouterLink, TopNav },
  setup() {
    const copyState = ref('idle')

    const fallbackCopy = (text) => {
      const textarea = document.createElement('textarea')
      textarea.value = text
      textarea.setAttribute('readonly', '')
      textarea.style.position = 'fixed'
      textarea.style.opacity = '0'
      textarea.style.pointerEvents = 'none'
      document.body.appendChild(textarea)
      textarea.focus()
      textarea.select()
      const ok = document.execCommand('copy')
      document.body.removeChild(textarea)
      return ok
    }

    const handleCopyEmail = async () => {
      const email = 'thswnsgh00@naver.com'
      let ok = false

      try {
        if (navigator.clipboard && window.isSecureContext) {
          await navigator.clipboard.writeText(email)
          ok = true
        } else {
          ok = fallbackCopy(email)
        }
      } catch {
        ok = fallbackCopy(email)
      }

      copyState.value = ok ? 'success' : 'fail'
      setTimeout(() => {
        copyState.value = 'idle'
      }, 1500)
    }

    return { copyState, handleCopyEmail, projects, stack }
  },
  template: `
    <TopNav show-contact />

    <section class="hero glass reveal">
      <div class="hero-grid">
        <div class="hero-copy">
          <p class="kicker">Software Engineer Portfolio</p>
          <h1>Junho Son Portfolio</h1>
          <p class="lead">
            메카트로닉스공학부 제어 전공 기반으로 스마트팩토리, 자동화, 물류 도메인 문제를 해결하고 있습니다.
            하드웨어와 소프트웨어를 연결해 실제 현장에서 동작하는 시스템 구현에 집중합니다.
          </p>
          <p class="hero-note">효율 우선 문제 해결, 자동화·최적화 기반 반복 비용 절감.</p>
        </div>

        <div class="hero-photo-wrap" aria-label="profile photo">
          <img src="/profile-junho.jpg" alt="Junho Son" class="hero-photo" />
        </div>
      </div>
    </section>

    <section class="bento">
      <article class="card large glass reveal" id="projects">
        <div class="card-head">
          <h2>Featured Projects</h2>
          <p class="card-sub">2026 Portfolio Projects</p>
        </div>
        <div class="project-list">
          <RouterLink
            v-for="p in projects"
            :key="p.id"
            :to="'/project/' + p.id"
            class="project project-link"
          >
            <div class="project-meta">
              <h3>{{ p.title }}</h3>
              <small>{{ p.tag }}</small>
            </div>
            <p><EmphasisText :text="p.summary" /></p>
            <div class="project-cta">프로젝트 상세 보기</div>
          </RouterLink>
        </div>
      </article>

      <article class="card stats glass reveal">
        <h2>Focus</h2>
        <ul>
          <li>
            <strong>Smart Factory</strong>
            <span>현장형 자동화 시스템 구현</span>
          </li>
          <li>
            <strong>Automation & Logistics</strong>
            <span>팔레타이징/디팔레타이징 공정 자동화</span>
          </li>
          <li>
            <strong>Control & Integration</strong>
            <span>제어 로직과 관제 시스템 통합</span>
          </li>
          <li>
            <strong>Autonomous Parking</strong>
            <span>자율주차 주행과 관제 시스템 연동</span>
          </li>
          <li>
            <strong>AIoT Data Flow</strong>
            <span>센서·영상 데이터 기반 실시간 상태 처리</span>
          </li>
        </ul>
      </article>

      <article class="card stack glass reveal" id="stack">
        <h2>Tech Stack</h2>
        <div class="chips">
          <span v-for="s in stack" :key="s">{{ s }}</span>
        </div>
      </article>

      <article class="card contact glass reveal" id="contact">
        <h2>Contact</h2>
        <p>
          <b>Email</b>
          <br />
          <span class="contact-row">
            <span>thswnsgh00@naver.com</span>
            <button type="button" class="copy-btn" @click="handleCopyEmail">
              {{ copyState === 'success' ? '복사됨' : copyState === 'fail' ? '실패' : '복사' }}
            </button>
          </span>
        </p>
        <p>
          <b>GitHub</b>
          <br />
          <a href="https://github.com/junoeasy" target="_blank" rel="noreferrer">
            github.com/junoeasy
          </a>
        </p>
      </article>
    </section>

    <footer class="foot">Draft v3.3 Project Detail Routes</footer>
  `,
}

export const ProjectDetailPage = {
  components: { EmphasisText, RouterLink, TopNav },
  setup() {
    const route = useRoute()
    const router = useRouter()
    const project = computed(() => projects.find((p) => p.id === route.params.projectId))
    const lightboxImage = ref(null)
    const lightboxVideo = ref(null)
    const lightboxVideoRef = ref(null)
    const inlineVideoRefs = new Map()

    const closeLightbox = () => {
      lightboxImage.value = null
      lightboxVideo.value = null
    }

    const onKeyDown = (event) => {
      if (event.key === 'Escape') closeLightbox()
    }

    const setInlineVideoRef = (src, element) => {
      if (element) inlineVideoRefs.set(src, element)
    }

    const videoType = (src) => (src.toLowerCase().endsWith('.mov') ? 'video/quicktime' : 'video/mp4')

    const setDefaultPlaybackRate = (event) => {
      event.currentTarget.defaultPlaybackRate = 2
      event.currentTarget.playbackRate = 2
    }

    const openVideo = (item) => {
      const inline = inlineVideoRefs.get(item.src)
      lightboxVideo.value = {
        src: item.src,
        caption: item.caption,
        currentTime: inline?.currentTime ?? 0,
        playbackRate: inline?.playbackRate ?? 2,
        paused: inline?.paused ?? true,
      }
    }

    const syncLightboxVideoMetadata = (event) => {
      const video = event.currentTarget
      video.defaultPlaybackRate = lightboxVideo.value?.playbackRate ?? 2
      video.playbackRate = lightboxVideo.value?.playbackRate ?? 2
      const duration = Number.isFinite(video.duration) ? video.duration : 0
      const initialTime = lightboxVideo.value?.currentTime ?? 0
      const maxSeek = duration > 0 ? duration : initialTime
      const targetTime = Math.min(initialTime, maxSeek)
      video.currentTime = Math.max(0, targetTime)

      if (!lightboxVideo.value?.paused) {
        const playPromise = video.play()
        if (playPromise?.catch) playPromise.catch(() => {})
      }
    }

    onMounted(() => {
      if (!project.value) router.replace('/')
      window.addEventListener('keydown', onKeyDown)
    })

    onBeforeUnmount(() => {
      window.removeEventListener('keydown', onKeyDown)
    })

    watch([lightboxImage, lightboxVideo], ([image, video], _old, onCleanup) => {
      if (!image && !video) return
      const prev = document.body.style.overflow
      document.body.style.overflow = 'hidden'
      onCleanup(() => {
        document.body.style.overflow = prev
      })
    })

    watch(lightboxVideo, async (modalState, _old, onCleanup) => {
      if (!modalState) return
      await nextTick()

      const modalVideo = lightboxVideoRef.value
      const inline = inlineVideoRefs.get(modalState.src)
      if (!modalVideo || !inline) return

      const onTimeUpdate = () => {
        inline.currentTime = modalVideo.currentTime
      }
      const onRateChange = () => {
        inline.playbackRate = modalVideo.playbackRate
        inline.defaultPlaybackRate = modalVideo.playbackRate
      }
      const onPlay = () => {
        const playPromise = inline.play()
        if (playPromise?.catch) playPromise.catch(() => {})
      }
      const onPause = () => {
        inline.pause()
      }

      modalVideo.addEventListener('timeupdate', onTimeUpdate)
      modalVideo.addEventListener('ratechange', onRateChange)
      modalVideo.addEventListener('play', onPlay)
      modalVideo.addEventListener('pause', onPause)

      onCleanup(() => {
        modalVideo.removeEventListener('timeupdate', onTimeUpdate)
        modalVideo.removeEventListener('ratechange', onRateChange)
        modalVideo.removeEventListener('play', onPlay)
        modalVideo.removeEventListener('pause', onPause)
      })
    })

    return {
      closeLightbox,
      lightboxImage,
      lightboxVideo,
      lightboxVideoRef,
      openVideo,
      project,
      setDefaultPlaybackRate,
      setInlineVideoRef,
      syncLightboxVideoMetadata,
      videoType,
    }
  },
  template: `
    <template v-if="project">
      <TopNav />

      <section class="detail glass reveal">
        <p class="kicker">Project Detail</p>

        <div class="detail-title-row">
          <h1 class="detail-title">{{ project.title }}</h1>

          <div v-if="project.id === 'autoparking-control'" class="detail-title-cta right">
            <a href="https://junoeasy.site/zerojuice" class="btn btn-cta-large">
              주차 관제 시스템 바로가기
            </a>
            <p class="detail-admin-hint">
              Admin: <code class="inline-code">admin</code> / <code class="inline-code">admin</code>
            </p>
          </div>

          <div v-if="project.id === 'itda-performance'" class="detail-title-cta right">
            <a href="https://junoeasy.site/itda" class="btn btn-cta-large">
              ITDA 바로가기
            </a>
          </div>
        </div>

        <div class="detail-meta">
          <span>{{ project.tag }}</span>
          <span>{{ project.year }}</span>
        </div>

        <article class="detail-card detail-intro">
          <h3>한 줄 설명</h3>
          <p class="detail-summary"><EmphasisText :text="project.summary" /></p>
        </article>

        <article class="detail-card detail-intro">
          <h3>내용</h3>
          <p class="detail-summary"><EmphasisText :text="project.detail.overview" /></p>
        </article>

        <div class="detail-grid">
          <article class="detail-card">
            <h3>내가 맡은 역할</h3>
            <ul>
              <li v-for="item in project.detail.role" :key="item">
                <EmphasisText :text="item" />
              </li>
            </ul>
          </article>

          <article class="detail-card">
            <h3>성과 및 개선점</h3>
            <ul>
              <li v-for="item in project.detail.result" :key="item">
                <EmphasisText :text="item" />
              </li>
            </ul>
          </article>

          <article class="detail-card detail-stack">
            <h3>사용 기술</h3>
            <div class="chips">
              <span v-for="item in project.detail.stack" :key="item">{{ item }}</span>
            </div>
          </article>
        </div>

        <article class="detail-media">
          <h3>이미지 / GIF / 영상(기본 2배속)</h3>
          <div class="media-grid">
            <figure
              v-for="item in project.detail.media"
              :key="item.type + '-' + item.src"
              class="media-card"
            >
              <div v-if="item.type === 'video'" class="media-video-wrap">
                <video
                  controls
                  playsinline
                  preload="metadata"
                  muted
                  :ref="(el) => setInlineVideoRef(item.src, el)"
                  @loadedmetadata="setDefaultPlaybackRate"
                >
                  <source :src="item.src" :type="videoType(item.src)" />
                  브라우저가 video 태그를 지원하지 않습니다.
                </video>
                <button type="button" class="media-zoom-btn" @click="openVideo(item)">
                  확대
                </button>
              </div>

              <iframe
                v-else-if="item.type === 'embed'"
                :src="item.src"
                :title="item.caption"
                loading="lazy"
                allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture"
                allowfullscreen
              />

              <button
                v-else
                type="button"
                class="media-image-btn"
                @click="lightboxImage = { src: item.src, caption: item.caption }"
              >
                <img :src="item.src" :alt="item.caption" loading="lazy" />
              </button>

              <figcaption>{{ item.caption }}</figcaption>
            </figure>
          </div>
        </article>

        <div class="detail-actions">
          <RouterLink to="/home/" class="btn btn-main">프로젝트 목록으로</RouterLink>
        </div>
      </section>

      <div v-if="lightboxImage" class="lightbox" role="dialog" aria-modal="true" @click="lightboxImage = null">
        <figure class="lightbox-panel" @click.stop>
          <button type="button" class="lightbox-close" @click="lightboxImage = null">닫기</button>
          <img :src="lightboxImage.src" :alt="lightboxImage.caption" />
          <figcaption>{{ lightboxImage.caption }}</figcaption>
        </figure>
      </div>

      <div v-if="lightboxVideo" class="lightbox" role="dialog" aria-modal="true" @click="lightboxVideo = null">
        <figure class="lightbox-panel" @click.stop>
          <button type="button" class="lightbox-close" @click="lightboxVideo = null">닫기</button>
          <video
            ref="lightboxVideoRef"
            controls
            playsinline
            :autoplay="!lightboxVideo.paused"
            muted
            @loadedmetadata="syncLightboxVideoMetadata"
          >
            <source :src="lightboxVideo.src" :type="videoType(lightboxVideo.src)" />
            브라우저가 video 태그를 지원하지 않습니다.
          </video>
          <figcaption>{{ lightboxVideo.caption }}</figcaption>
        </figure>
      </div>
    </template>
  `,
}
</script>

<template>
  <div class="app">
    <div class="bg-orb orb-a" aria-hidden="true"></div>
    <div class="bg-orb orb-b" aria-hidden="true"></div>
    <div class="bg-grid" aria-hidden="true"></div>
    <main class="shell">
      <RouterView />
    </main>
  </div>
</template>
