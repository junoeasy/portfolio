import { createApp } from 'vue'
import { createRouter, createWebHistory } from 'vue-router'
import './index.css'
import App, { HomePage, ProjectDetailPage } from './App.vue'

const router = createRouter({
  history: createWebHistory(),
  routes: [
    { path: '/', redirect: '/home/' },
    { path: '/home/', alias: '/home', component: HomePage },
    { path: '/project/:projectId', component: ProjectDetailPage },
    { path: '/:pathMatch(.*)*', redirect: '/home/' },
  ],
})

createApp(App).use(router).mount('#app')
